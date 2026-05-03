# cppring

This project is a free and open source CLI app for uploading and downloading individual files.

## Table of Contents

- [Getting Started](#getting-started)
- [License](#license)

## Getting Started

```bash
mkdir build
cd build/
cmake ..
make
./main
```

Parser는 쉽게 말하면:

> **토큰 목록을 문법 구조로 묶어서 AST를 만드는 역할**입니다.

예를 들어 입력이:

```txt
x = add(a, b + 3)
```

Lexer는 이렇게만 봅니다:

```txt
IDENTIFIER(x)
ASSIGN(=)
IDENTIFIER(add)
LPAREN(()
IDENTIFIER(a)
COMMA(,)
IDENTIFIER(b)
PLUS(+)
INTEGER(3)
RPAREN())
```

Lexer는 “이게 무슨 구조인지” 모릅니다.

Parser는 이걸 보고 이렇게 이해합니다:

```txt
=
├── x
└── add
    ├── a
    └── +
        ├── b
        └── 3
```

즉 parser는:

```txt
x = add(a, b + 3)
```

를

```txt
x에 add(a, b + 3)의 결과를 넣는 문장
```

으로 해석하는 단계입니다.

핵심 함수 역할은 이렇게 보면 됩니다.

```cpp
assignment()
```

`=` 있는지 확인합니다.

```txt
x = 3 + 4
```

이면 `=`를 루트로 만듭니다.

```txt
=
├── x
└── +
    ├── 3
    └── 4
```

---

```cpp
expr()
```

`+`, `-`를 처리합니다.

```txt
a + b - c
```

를 이런 식으로 묶습니다.

```txt
-
├── +
│   ├── a
│   └── b
└── c
```

---

```cpp
term()
```

`*`, `/`를 처리합니다.

```txt
a + b * c
```

에서 `b * c`를 먼저 묶게 해줍니다.

```txt
+
├── a
└── *
    ├── b
    └── c
```

---

```cpp
factor()
```

가장 작은 단위를 처리합니다.

가능한 것들:

```txt
123
x
(a + b)
add(a, b)
```

즉 `factor()`는 숫자, 변수, 괄호, 함수 호출을 처리합니다.

---

제일 중요한 흐름은 이거예요.

```txt
parse()
  └── assignment()
        └── expr()
              └── term()
                    └── factor()
```

왜 이렇게 나누냐면 **우선순위 때문**입니다.

```txt
a + b * c
```

에서 `*`가 `+`보다 먼저 계산되어야 하니까:

```txt
expr()  → +, -
term()  → *, /
factor() → 숫자, 변수, 괄호
```

이렇게 계층을 나눈 겁니다.

한 줄로 정리하면:

> Parser는 `현재 토큰`을 보면서, 문법 규칙에 맞게 토큰을 소비하고, 소비한 토큰들을 AST 노드로 연결하는 코드입니다.

## License

This project is licensed under the MIT License. For more information, see the [LICENSE](./LICENSE) file.
