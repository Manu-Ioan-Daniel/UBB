# Lab 5 - Inmultirea polinoamelor

## Algoritmi

Coeficientii sunt stocati in ordinea crescatoare a puterilor. Pentru doi vectori cu lungimile n si m, produsul are n + m - 1 pozitii.

- Algoritmul regular calculeaza coeficientul de pe pozitia k adunand produsele a[i] * b[k - i] pentru indicii valizi. Complexitatea este O(n * m), respectiv O(n^2) pentru lungimi egale.
- Karatsuba completeaza vectorii cu zerouri pana la aceeasi putere a lui 2. La fiecare pas, imparte fiecare polinom in doua parti de lungime h. Calculeaza produsul partilor de jos L, produsul partilor de sus H si produsul sumelor partilor S. Rezultatul este L + (S - L - H) * x^h + H * x^(2h). Subproblemele cu cel mult 32 de coeficienti folosesc algoritmul regular. Pentru o lungime completata N, complexitatea este O(N^log2(3)).
- Pentru bonus, cifrele numerelor naturale sunt tratate ca niste coeficienti, incepand cu cifra unitatilor. Dupa inmultire, transportul in baza 10 transforma coeficientii produsului in cifre, iar zerourile de la inceput sunt eliminate.

## Sincronizare

- In varianta regular paralela, cele trei fire calculeaza ciclic coeficientii rezultatului. Firul principal calculeaza pozitiile 0, 3, 6 si asa mai departe, iar firele auxiliare pornesc de la 1 si 2. Fiecare pozitie este scrisa de un singur fir, iar operanzii sunt doar cititi. Firul principal foloseste `join()` inainte sa returneze rezultatul.
- In varianta Karatsuba paralela, cele trei produse de la primul nivel sunt independente. Doua ruleaza prin `std::async`, iar al treilea ruleaza pe firul principal. Fiecare produs foloseste recursie secventiala. Firul principal obtine cele doua rezultate prin `get()` si apoi combina produsele.

## Masuratori

Programul a fost compilat in modul Release cu GCC 15.2.0 si rulat pe un AMD Ryzen 5 7600X. Timpii sunt medianele a cinci executii pentru fiecare combinatie de algoritm si dimensiune, in milisecunde. Toate variantele au primit aceleasi date la fiecare dimensiune. Generarea datelor, conversia initiala a numerelor in cifre si calcularea rezultatului de referinta au avut loc in afara masuratorilor. Timpii includ alocarea rezultatului, pornirea si asteptarea firelor unde este cazul, verificarea rezultatului si, pentru bonus, transportul in baza 10 si conversia produsului in text.

| Date | Dimensiuni | Regular secvential | Regular paralel | Karatsuba secvential | Karatsuba paralel |
|---|---:|---:|---:|---:|---:|
| Coeficienti | 511 x 389 | 0.0434 | 0.1632 | 0.0868 | 0.1668 |
| Coeficienti | 2048 x 2048 | 1.0017 | 0.4580 | 0.5240 | 0.3959 |
| Coeficienti | 8192 x 8192 | 15.6184 | 6.2741 | 4.7022 | 2.1448 |
| Cifre | 511 x 389 | 0.0438 | 0.1561 | 0.0489 | 0.1470 |
| Cifre | 2048 x 2048 | 0.8284 | 0.5138 | 0.4504 | 0.3529 |
| Cifre | 8192 x 8192 | 16.0983 | 5.8563 | 4.8012 | 2.2289 |

Pentru datele de 511 x 389, algoritmul regular secvential a fost cel mai rapid. Calculul este suficient de scurt incat pornirea si asteptarea firelor cresc timpul total. Pentru datele de 2048 x 2048 si 8192 x 8192, Karatsuba paralel a fost cel mai rapid. La 8192 de coeficienti, a fost de aproximativ 7.3 ori mai rapid decat algoritmul regular secvential si de aproximativ 2.2 ori mai rapid decat Karatsuba secvential.
