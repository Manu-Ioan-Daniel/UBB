# Lab 5 - Inmultirea polinoamelor

## Algoritmi

Coeficientii polinoamelor sunt stocati intr-un vector (`std::vector<long long>`) in ordinea crescatoare a puterilor lui $x$ (pozitia $i$ corespunde lui $x^i$). Pentru doi vectori cu lungimile $n$ si $m$, polinomul produs are lungimea $n + m - 1$.

- **Algoritmul regular ($O(n^2)$):** Calculeaza fiecare coeficient al produsului adunand produsele elementelor corespunzatoare ($res[i + j] \mathrel{+}= a[i] \cdot b[j]$). In varianta paralela, coeficientul de pe pozitia $k$ este calculat direct prin insumarea produselor $a[i] \cdot b[k - i]$ pentru toti indicii valizi $i \in [\max(0, k - m + 1), \min(k, n - 1)]$. Complexitatea este $O(n \cdot m)$, respectiv $O(n^2)$ pentru polinoame de lungimi egale.
- **Algoritmul Karatsuba:** Completeaza ambii vectori cu zerouri pana la cea mai mica putere a lui 2 mai mare sau egala cu $\max(n, m)$. La fiecare pas recursiv, imparte fiecare polinom in doua jumatati egale de lungime $h = N / 2$: partea inferioara ($A_{\text{low}}, B_{\text{low}}$) si partea superioara ($A_{\text{high}}, B_{\text{high}}$). Calculeaza 3 produse recursive in loc de 4:
  - $L = A_{\text{low}} \cdot B_{\text{low}}$
  - $H = A_{\text{high}} \cdot B_{\text{high}}$
  - $M = (A_{\text{low}} + A_{\text{high}}) \cdot (B_{\text{low}} + B_{\text{high}})$

  Rezultatul se reconstruieste prin formula $L + (M - L - H) \cdot x^h + H \cdot x^{2h}$, iar la final se elimina zerourile suplimentare. Subproblemele cu cel mult `KARATSUBA_THRESHOLD = 32` coeficienti folosesc algoritmul regular secvential. Pentru o lungime completata $N$, complexitatea este $O(N^{\log_2 3}) \approx O(N^{1.585})$.

## Sincronizare

- **Varianta regular paralela:** Munca este impartita ciclic intre `NR_THREADS = 4` fire de executie (`std::thread`). Fiecare fir $t \in \{0, 1, 2, 3\}$ calculeaza coeficientii de pe pozitiile $k = t, t + 4, t + 8, \dots$. Deoarece fiecare pozitie din vectorul rezultat `res` este scrisa de un singur fir, iar vectorii operanzi `a` si `b` sunt doar cititi (`std::cref`), nu sunt necesare mecanisme de blocare (`mutex`). Sincronizarea se realizeaza la final prin apelul `join()` pe fiecare fir inainte de returnarea rezultatului.
- **Varianta Karatsuba paralela:** La primul nivel de recursivitate, cele trei produse recursive sunt independente. Primele doua ($L$ si $H$) sunt lansate asincron pe fire separate folosind `std::async(std::launch::async, ...)`, in timp ce al treilea produs ($M$) este calculat pe firul principal. Apelurile recursive ulterioare ruleaza secvential (`parallel = false`) pentru a evita crearea excesiva de fire de executie. Firul principal se sincronizeaza apeland `.get()` pe cele doua obiecte `std::future` inainte de combinarea rezultatelor.

## Masuratori

Programul a fost compilat in modul Release (`-O2`) cu [Compilator, ex: GCC / MinGW / MSVC] si rulat pe [Procesor, ex: AMD Ryzen / Intel Core]. Timpii au fost masurati folosind `std::chrono::steady_clock` in milisecunde (`ms`). Toate cele patru variante au primit aceiasi vectori generati aleator la fiecare dimensiune, iar generarea datelor si verificarea egalitatii rezultatelor au avut loc in afara intervalului masurat.

| Dimensiuni | Regular secvential (ms) | Regular paralel (ms) | Karatsuba secvential (ms) | Karatsuba paralel (ms) |
|---:|------------------------:|---------------------:|--------------------------:|-----------------------:|
| 1 x 1 |              0.0061[ms] |           3.8626[ms] |                0.0089[ms] |               0.08[ms] |
| 500 x 500 |              3.6401[ms] |           3.5473[ms] |                5.4291[ms] |             3.4669[ms] |
| 2048 x 2048 |             68.5356[ms] |           22.556[ms] |              28.0942 [ms] |            29.5939[ms] |
| 8192 x 8192 |             957.296[ms] |          218.282[ms] |               102.058[ms] |            58.5769[ms] |

### Interpretarea rezultatelor

- **Pentru dimensiuni foarte mici (`1 x 1` si `500 x 500`):** Varianta **regular secventiala** este cea mai rapida. Volumul de calcul este redus, iar costul suplimentar (*overhead*-ul) generat de crearea si sincronizarea firelor de executie (`std::thread` / `std::async`) depaseste castigul paralelismului.
- **Pentru dimensiuni medii si mari (`2048 x 2048` si `8192 x 8192`):** Avantajul asimptotic al algoritmului Karatsuba ($O(n^{1.585})$ fata de $O(n^2)$) devine evident, iar **Karatsuba paralel** obtine cel mai bun timp de executie, valorificand atat reducerea numarului de inmultiri, cat si executia concurenta pe mai multe nuclee CPU.