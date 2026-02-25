# Tema 1 - Transpiler C → x86 Assembly

**Autor:** Dieaconu Robert Cristian  
**Grupa:** 324CD

## Descriere

Acest proiect implementează un **transpiler** care citește cod C simplificat de la `stdin` și îl traduce în instrucțiuni x86 Assembly, afișând rezultatul la `stdout`.

Transpilerul recunoaște un subset restrâns al limbajului C și generează instrucțiuni assembly de tip x86 (32-bit, registre de tip `eax`, `ebx`, etc.).

## Structura proiectului

```
.
├── main.c      # Sursa principală a transpilerului
├── Makefile    # Fișier de build
└── README.md   # Documentație
```

## Compilare

```bash
make
```

Executabilul `transpiler` va fi generat în directorul părinte (`../transpiler`).

Pentru a șterge fișierele generate:

```bash
make clean
```

## Utilizare

```bash
./transpiler < input.c > output.asm
```

Sau interactiv:

```bash
./transpiler
```

## Construcții C suportate

### Atribuire

```c
x = 5;
x = y;
```

### Operații aritmetice și pe biți (variabilă OP număr)

```c
x = y + 5;
x = y - 3;
x = y * 2;
x = y / 4;
x = y << 1;
x = y >> 2;
x = y & 0xFF;
x = y | 1;
x = y ^ 3;
```

### Operații între două variabile

```c
x = y + z;
x = y - z;
x = y * z;
x = y / z;
x = y & z;
x = y | z;
x = y ^ z;
```

### Instrucțiunea `if`

```c
if (x == 5) {
    ...
}
```

Condiții suportate: `==`, `!=`, `<`, `>`, `<=`, `>=`

### Bucla `while`

```c
while (x < 10) {
    ...
}
```

### Bucla `for`

```c
for (i = 0; i < 10; i = i + 1) {
    ...
}
```

## Instrucțiuni assembly generate

| Construcție C        | Assembly generat                  |
|----------------------|-----------------------------------|
| `x = 5`              | `MOV ecx, 5`                      |
| `x = y`              | `MOV ecx, eyx`                    |
| `x = y + 5`          | `ADD eyx, 5`                      |
| `x = y - 5`          | `SUB eyx, 5`                      |
| `x = y * 5`          | `MUL 5` (sau `MOV eax`/`MUL`/`MOV`) |
| `x = y / 5`          | `DIV 5` (via `eax`)               |
| `x = y << 2`         | `SHL eyx, 2`                      |
| `x = y >> 2`         | `SHR eyx, 2`                      |
| `if (x == 5) {`      | `CMP ecx, 5` + `JNE end_label`    |
| `while (x < 10) {`   | `start_loop:` + `CMP` + `JGE`     |
| `for (i = 0; ...) {` | `MOV` + `start_loop:` + `CMP` + jump |
| `}`                  | `JMP start_loop` / `end_label:`   |

## Detalii de implementare

- Variabilele cu o literă (ex. `x`, `i`) sunt mapate la registrele x86 de forma `e<litera>x` (ex. `x` → `exx`, `a` → `eax`).
- Împărțirea și înmulțirea utilizează registrul `eax` ca registru intermediar.
- Împărțirea la zero generează instrucțiunea `Error`.
- Bucla `for` incrementează automat variabila de control la finalul blocului.
- Bucla `while` nu incrementează automat — instrucțiunile de modificare a variabilei trebuie incluse explicit în corp.
