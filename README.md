# Porównanie algorytmów
Dla parametrów N = 10, K = 23 uruchomiony został algorytm zachłanny ulosowiony oraz algorytm zachłanny ulosowiony z zaimplementowanym symulowanym wyżarzaniem.

Algorytm zachłanny ulosowiony został wykonany 400000 razy, natomiast algorytm z metaheurystyką 1000 razy.
<code>
$ time ./grafy_greedy_random.exe 400000
$ time ./grafy_wyzarzanie.exe 1000
</code>

Czas trwania algorytmu zachłannego ulosowionego:
<code>
real    0m44.286s
user    0m0.000s
sys     0m0.031s
</code>

Czas trwania algorytmu z symulowanym wyżarzaniem:
<code>
real    0m42.102s
user    0m0.000s
sys     0m0.046s
</code>

Wyniki wykonania algorytmu zachłannego ulosowionego:
<code>
Najblizszy graf:
Ik|zWQOXg
dystans: 3.659142688248e-01
</code>

Wyniki wykonania algorytmu z symulowanym wyżarzaniem:
<code>
Znaleziono graf!
0 0 1 1 1 0 1 0 0 0
0 0 0 0 0 0 0 0 0 0
1 0 0 1 1 1 1 1 1 1
1 0 1 0 0 1 0 0 1 1
1 0 1 0 0 1 0 0 0 1
0 0 1 1 1 0 1 1 1 0
1 0 1 0 0 1 0 1 0 1
0 0 1 0 0 1 1 0 0 0
0 0 1 1 0 1 0 0 0 0
0 0 1 1 1 0 1 0 0 0
ITg|HKsM_
Znaleziono graf!
0 1 1 1 1 0 0 1 1 0
1 0 1 1 1 0 0 1 1 0
1 1 0 1 1 1 0 0 1 1
1 1 1 0 0 0 0 0 0 0
1 1 1 0 0 0 0 0 1 0
0 0 1 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 1 0
1 1 0 0 0 0 0 0 1 0
1 1 1 0 1 0 1 1 0 1
0 0 1 0 0 0 0 0 1 0
I~w_EBjGG
Znaleziono graf!
0 1 1 1 1 0 0 0 1 1
1 0 1 0 0 1 0 0 1 1
1 1 0 0 0 1 0 0 1 1
1 0 0 0 1 0 1 1 1 1
1 0 0 1 0 0 1 0 1 1
0 1 1 0 0 0 0 1 1 1
0 0 0 1 1 0 0 0 1 1
0 0 0 1 0 1 0 0 1 0
1 1 1 1 1 1 1 1 0 1
1 1 1 1 1 1 1 0 1 0
I{d_oj~~g
Znaleziono graf!
0 1 0 0 1 1 0 1 1 1
1 0 1 1 1 0 0 1 0 0
0 1 0 0 0 1 0 1 0 1
0 1 0 0 0 1 0 1 0 1
1 1 0 0 0 0 0 1 0 0
1 0 1 1 0 0 0 1 1 0
0 0 0 0 0 0 0 0 0 0
1 1 1 1 1 1 0 0 1 1
1 0 0 0 0 1 0 1 0 0
1 0 1 1 0 0 0 1 0 0
IiqoFyDkO
Znaleziono graf!
0 1 1 1 1 0 0 1 1 0
1 0 0 1 0 0 0 1 1 0
1 0 0 1 0 0 0 1 1 0
1 1 1 0 1 0 0 1 1 0
1 0 0 1 0 0 0 0 0 0
0 0 0 0 0 0 1 0 0 0
0 0 0 0 0 1 0 0 0 0
1 1 1 1 0 0 0 0 1 1
1 1 1 1 0 0 0 1 0 1
0 0 0 0 0 0 0 1 1 0
Ivc?Nbp?W
Znaleziono graf!
0 1 0 0 0 0 1 0 1 1
1 0 1 0 0 1 0 0 0 1
0 1 0 1 0 0 0 1 0 1
0 0 1 0 0 0 1 1 1 0
0 0 0 0 0 0 0 0 0 0
0 1 0 0 0 0 1 0 1 1
1 0 0 1 0 1 0 1 0 0
0 0 1 1 0 0 1 0 1 0
1 0 0 1 0 1 0 1 0 0
1 1 1 0 0 1 0 0 0 0
Ih@CheTx?
</code>

W podobnym czasie algorytm zachłanny ulosowiony nie znalazł grafu całkowitego, podczas gdy algorytm z symulowanym wyżarzaniem znalazł 6 grafów całkowitych.
