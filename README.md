# KKT_COLVER

## Решение задачи

$$
\min_x f(x), \qquad f(x)=\frac12 x^\top Qx+c^\top x, \qquad Ax\le b.
$$

Минимизация сводится к максимизации

$$
\max_x F(x), \qquad F(x)=-f(x), \qquad g(x)=Ax-b\le 0.
$$

Для каждого набора активных ограничений $I$ решаем систему

```math
\begin{cases}
Qx+c+A_I^\top\lambda_I=0,\\
A_Ix=b_I.
\end{cases}
```

Здесь $A_I$ и $b_I$ содержат строки и компоненты с индексами из $I$. Принимаем решение, для которого $Ax\le b$ и $\lambda_I\ge 0$.

В блочной форме эта СЛАУ записывается как $Kz=r$

```math
\begin{pmatrix}
Q & A_I^\top \\
A_I & 0
\end{pmatrix}
\begin{pmatrix}
x \\
\lambda_I
\end{pmatrix}
= \begin{pmatrix}
-c \\
b_I
\end{pmatrix}.
```

Идея: задача свелась к составлению $2^n$ СЛАУ вида

```math
\begin{pmatrix}
Q & A_I^\top \\
A_I & 0
\end{pmatrix}
\begin{pmatrix}
x \\
\lambda_I
\end{pmatrix}
= \begin{pmatrix}
-c \\
b_I
\end{pmatrix},
```

их решению и проверке условий допустимости.

## Запуск

Нужны Git, CMake, компилятор C++17, Eigen 3.4 и Python 3.

```bash
git clone https://github.com/PaulBurs/KKT_COLVER.git
cd KKT_COLVER
python3 -m venv build/.venv
build/.venv/bin/python -m pip install -r requirements.txt
cmake -S . -B build -DBUILD_TESTING=OFF -DPython3_EXECUTABLE="$PWD/build/.venv/bin/python"
cmake --build build --target kkt_example
build/.venv/bin/python scripts/plot_kkt.py build/kkt_example
```

График сохраняется в `graph/kkt_control.png`.

## Запуск `kkt_example`

CMake собирает `examples/kkt_example.cpp` в программу `kkt_example`. Из корня проекта выполните

```bash
cmake -S . -B build -DBUILD_TESTING=OFF
cmake --build build --target kkt_example
./build/kkt_example
```

Для каждого из четырёх значений `a` программа печатает оптимум, значение функции, активные ограничения и множители ККТ.
