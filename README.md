# Miller-Rabin Prime Checker

Miller-Rabin 소수 판정 알고리즘을 C Library로 구현하고, Static Linking, Dynamic Linking, Runtime Linking 방식으로 실행하는 방법을 정리하였습니다.

`unsigned long long` 범위의 정수 `n`이 소수인지 판정하는 `isPrime()` 함수를 구현하였습니다.

## Development Environment

| Category | Specification |
|---|---|
| OS | Ubuntu 20.04 |
| Compiler | GCC 9.4.0 |

## Repository Structure

```bash
├── prime_checker.h          # Library Header File
├── prime_checker.c          # Library Source File
├── prime_test.c             # Static/Dynamic Linking Test Code
├── prime_test_runtime.c     # Runtime Linking Test Code
├── libprime_checker.a       # Static Library
├── libprime_checker.so      # Shared Library
└── README.md
```

## Code Description

### 1. prime_checker.h

```c
typedef unsigned long long ull;

int checkPrime(ull n, ull base);
int isPrime(ull n);
ull fastPower(ull x, ull y, ull m);
```

| Function | Description |
|---|---|
| `isPrime(n)` | `n`이 소수이면 1, 그렇지 않으면 0을 반환합니다. |
| `fastPower(x, y, m)` | 모듈러 거듭제곱을 통해 `(x^y mod m)`을 계산합니다. |
| `checkPrime(n, base)` | 주어진 `base`를 이용하여 Miller-Rabin 검사를 수행합니다. |

### 2. prime_checker.c

**① Modular Multiplication (`mul`)**

두 수의 곱셈 과정에서 발생할 수 있는 Overflow를 방지하기 위해 `unsigned __int128` 자료형을 사용하였습니다. 곱셈 결과를 128비트 정수로 계산한 후 모듈러 연산을 수행하여 정확한 나머지를 구합니다.

**② Fast Exponentiation (`fastPower`)**

Binary Exponentiation 알고리즘을 적용하였습니다. 지수 `y`가 홀수이면 결과에 `x`를 곱하고, 매 반복마다 `x`를 제곱한 후 `y`를 2로 나누어 계산합니다.

시간 복잡도는 `O(log y)`입니다.

**③ Miller-Rabin Test (`checkPrime`)**

`n - 1 = 2^s * k` (`k`는 홀수) 형태로 분해한 후 `base^k mod n`을 계산하여 Miller-Rabin 검사를 수행합니다.

계산 결과가 1 또는 `n - 1`이면 해당 검사를 통과합니다. 그렇지 않은 경우 반복적인 제곱 연산을 통해 `n - 1`이 되는지 확인합니다.

`base`가 `n`의 배수인 경우에는 해당 검사를 통과한 것으로 처리합니다.

**④ Prime Check (`isPrime`)**

입력값이 2보다 작으면 0을 반환합니다. 그 외에는 다음 12개의 Base를 사용하여 소수 여부를 검사합니다.

```c
{2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37}
```

검사 중 하나라도 실패하면 0을 반환하고, 모든 검사를 통과하면 1을 반환합니다.

### 3. prime_test.c

Static Linking과 Dynamic Linking의 동작을 확인하기 위한 Test Code입니다.

`prime_checker.h`를 포함하고 `isPrime()` 함수를 직접 호출하도록 구현하였습니다. 명령줄 인자로 전달된 정수들을 차례대로 검사하고, 각 정수의 소수 여부를 출력합니다.

### 4. prime_test_runtime.c

Runtime Linking의 동작을 확인하기 위한 Test Code입니다.

Header File을 포함하지 않고 `dlopen()`으로 Shared Library를 불러온 후, `dlsym()`으로 `isPrime()` 함수의 주소를 가져와 호출하도록 구현하였습니다.

라이브러리 로딩 및 함수 주소 조회에 실패하면 `dlerror()`를 통해 오류 원인을 출력하도록 구현하였습니다.

## Static Linking

**1. Object File 생성**

```bash
gcc -c prime_checker.c -o prime_checker.o
```

**2. Static Library 생성**

```bash
ar -rcs libprime_checker.a prime_checker.o
```

**3. 실행 파일 생성**

```bash
gcc -static prime_test.c -L. -lprime_checker -o prime_test_static
```

<img width="850" height="110" alt="static_linking_example" src="https://github.com/user-attachments/assets/66928626-4324-499d-8387-1b3d624387f2" />

## Dynamic Linking

**1. Object File 생성 (PIC 설정)**

```bash
gcc -c -fPIC prime_checker.c -o prime_checker_s.o
```

**2. Shared Library 생성**

```bash
gcc -shared prime_checker_s.o -o libprime_checker.so
```

**3. 실행 파일 생성**

```bash
gcc prime_test.c -L. -lprime_checker -o prime_test_shared
```

**4. Shared Library 검색 경로 설정**

```bash
export LD_LIBRARY_PATH=$(pwd)
```

<img width="850" height="110" alt="dynamic_linking_example" src="https://github.com/user-attachments/assets/4da68a27-8874-42d7-afc9-d7aff5d385e0" />

## Runtime Linking

**1. Object File 생성 (PIC 설정)**

```bash
gcc -c -fPIC prime_checker.c -o prime_checker_s.o
```

**2. Shared Library 생성**

```bash
gcc -shared prime_checker_s.o -o libprime_checker.so
```

**3. 실행 파일 생성**

```bash
gcc -rdynamic -o prime_test_runtime prime_test_runtime.c -ldl
```

<img width="850" height="110" alt="runtime_linking_example" src="https://github.com/user-attachments/assets/88aa8da9-5753-4ac3-a1d3-40889b51dd3b" />

`dlopen()`에서 지정한 경로를 통해 Shared Library를 불러오므로 별도의 `LD_LIBRARY_PATH` 설정은 필요하지 않습니다.

`libprime_checker.so`는 프로그램에서 지정한 경로에 위치해야 합니다.

## Test Cases

### 1. Static Linking

| Input | Result | Description |
|---|---|---|
| 0 | Not Prime | 경계값 |
| 1 | Not Prime | 경계값 |
| 2 | Prime | 가장 작은 소수 |
| 15 | Not Prime | 합성수 |
| 97 | Prime | 소수 |

### 2. Dynamic Linking

| Input | Result | Description |
|---|---|---|
| 3 | Prime | 소수 |
| 5 | Prime | 소수 |
| 9 | Not Prime | 합성수 |
| 25 | Not Prime | 합성수 |
| 561 | Not Prime | Carmichael Number |

### 3. Runtime Linking

| Input | Result | Description |
|---|---|---|
| 7 | Prime | 소수 |
| 49 | Not Prime | 합성수 |
| 101 | Prime | 소수 |
| 1009 | Prime | 소수 |
| 2147483647 | Prime | Mersenne Prime (`2^31 - 1`) |

## Notes

- `checkPrime()`은 `isPrime()` 내부에서 사용하는 함수입니다.
- 제출한 `.a` 및 `.so` 파일은 Ubuntu 환경에서 직접 빌드하였습니다.
