using System;
using System.Collections.Generic;
using System.Globalization;
using System.IO;
using System.Net.Sockets;
using System.Text;
using System.Threading;
using System.Threading.Tasks;

class Session : IDisposable
{
    private readonly Uri url;
    private readonly Socket conn = new Socket(SocketType.Stream, ProtocolType.Tcp);
    private readonly byte[] request;
    private readonly byte[] buffer = new byte[8192];
    private readonly StringBuilder headerLine = new StringBuilder();
    private readonly MemoryStream body = new MemoryStream();
    private readonly TaskCompletionSource<bool> finished = new TaskCompletionSource<bool>();
    private int sent;
    private long? contentLength;
    private bool readingStatus = true;
    private bool headersRead;

    public Session(Uri url)
    {
        this.url = url;
        request = Encoding.ASCII.GetBytes(
            $"GET {url.PathAndQuery} HTTP/1.0\r\nHost: {url.Authority}\r\nConnection: close\r\n\r\n");
    }

    private bool ProcessBuffer(int size)
    {
        int pos = 0;
        while (!headersRead && pos < size)
        {
            char c = (char)buffer[pos++];
            if (c == '\n')
            {
                ProcessHeaderLine(headerLine.ToString().TrimEnd('\r'));
                headerLine.Clear();
            }
            else
            {
                headerLine.Append(c);
            }
        }

        if (size == 0)
        {
            if (!headersRead || (contentLength.HasValue && body.Length != contentLength.Value))
                throw new IOException("bro");
            return true;
        }

        if (headersRead)
        {
            int count = size - pos;
            if (contentLength.HasValue)
                count = (int)Math.Min(count, contentLength.Value - body.Length);
            body.Write(buffer, pos, count);
        }
        return headersRead && body.Length == contentLength;
    }

    private void ProcessHeaderLine(string line)
    {
        if (readingStatus)
        {
            readingStatus = false;
            return;
        }

        if (line.Length == 0)
        {
            headersRead = true;
            return;
        }

        int colon = line.IndexOf(':');
        string name = line.Substring(0, colon);
        if (name.Equals("Content-Length", StringComparison.OrdinalIgnoreCase))
        {
            contentLength = long.Parse(line.Substring(colon + 1).Trim());
        }
    }

    public Task RunCallbacks()
    {
        RunCallback(() => conn.BeginConnect(url.IdnHost, url.Port, OnConnected, null));
        return finished.Task;
    }

    private void OnConnected(IAsyncResult ar)
    {
        RunCallback(() =>
        {
            conn.EndConnect(ar);
            BeginSend();
        });
    }

    private void BeginSend()
    {
        conn.BeginSend(request, sent, request.Length - sent, SocketFlags.None, OnSent, null);
    }

    private void OnSent(IAsyncResult ar)
    {
        RunCallback(() =>
        {
            AddSent(conn.EndSend(ar));
            if (sent < request.Length)
                BeginSend();
            else
                BeginReceive();
        });
    }

    private void BeginReceive()
    {
        conn.BeginReceive(buffer, 0, buffer.Length, SocketFlags.None, OnReceived, null);
    }

    private void OnReceived(IAsyncResult ar)
    {
        RunCallback(() =>
        {
            if (ProcessBuffer(conn.EndReceive(ar)))
                finished.SetResult(true);
            else
                BeginReceive();
        });
    }

    private void RunCallback(Action action)
    {
        action();
    }

    public Task RunContinuations()
    {
        return Connect().ContinueWith(task =>
        {
            task.GetAwaiter().GetResult();
            return SendWithContinuations();
        }).Unwrap();
    }

    private Task SendWithContinuations()
    {
        return Send().ContinueWith(task =>
        {
            AddSent(task.GetAwaiter().GetResult());
            return sent < request.Length ? SendWithContinuations() : ReceiveWithContinuations();
        }).Unwrap();
    }

    private Task ReceiveWithContinuations()
    {
        return Receive().ContinueWith(task =>
        {
            return ProcessBuffer(task.GetAwaiter().GetResult())
                ? Task.CompletedTask
                : ReceiveWithContinuations();
        }).Unwrap();
    }

    public async Task RunAsync()
    {
        await Connect();
        while (sent < request.Length)
            AddSent(await Send());

        while (!ProcessBuffer(await Receive()))
        {
        }
    }

    private void AddSent(int count)
    {
        if (count == 0)
            throw new IOException("rip conexiune");
        sent += count;
    }

    private Task Connect()
    {
        return SocketTask(
            callback => conn.BeginConnect(url.IdnHost, url.Port, callback, null),
            ar =>
            {
                conn.EndConnect(ar);
                return true;
            });
    }

    private Task<int> Send()
    {
        return SocketTask(
            callback => conn.BeginSend(request, sent, request.Length - sent, SocketFlags.None, callback, null),
            conn.EndSend);
    }

    private Task<int> Receive()
    {
        return SocketTask(
            callback => conn.BeginReceive(buffer, 0, buffer.Length, SocketFlags.None, callback, null),
            conn.EndReceive);
    }

    private static Task<T> SocketTask<T>(Action<AsyncCallback> begin, Func<IAsyncResult, T> end)
    {
        var promise = new TaskCompletionSource<T>(TaskCreationOptions.RunContinuationsAsynchronously);
        begin(ar => promise.SetResult(end(ar)));
        return promise.Task;
    }

    public long Save(string fileName)
    {
        using var file = File.Create(fileName);
        body.WriteTo(file);
        return body.Length;
    }

    public void Dispose()
    {
        conn.Dispose();
        body.Dispose();
    }
}

class Program
{
    static int Main(string[] args)
    {
        
        Directory.CreateDirectory("downloads");
        var downloads = new List<Task<bool>>();
        for (int i = 1; i < args.Length; i++)
            downloads.Add(Download(3, args[i], i));

        Task<bool[]> all = Task.WhenAll(downloads);
        all.Wait();
        return Array.IndexOf(all.Result, false) < 0 ? 0 : 1;
    }

    private static async Task<bool> Download(int method, string address, int index)
    {
        Uri url = new Uri(address);
        using var session = new Session(url);
        switch (method)
        {
            case 1: await session.RunCallbacks(); break;
            case 2: await session.RunContinuations(); break;
            case 3: await session.RunAsync(); break;
        }

        string name = Path.GetFileName(url.AbsolutePath);
        if (name.Length == 0)
            name = "index.html";
        string output = Path.Combine("downloads", $"{index}_{name}");
        long bytes = session.Save(output);
        Console.WriteLine($"{url} -> {output} ({bytes} bytes)");
        return true;
    }
}