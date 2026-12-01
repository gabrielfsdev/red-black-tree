# Contribuindo

## Compilar e rodar

Precisa apenas de `g++` e `make`. As ferramentas de estilo abaixo sao **opcionais**:
o projeto compila e executa sem elas.

```sh
make        # compila e gera o executavel ./rbtree
make run    # compila e executa
make test   # roda os testes (./rbtree --testes)
make exp    # roda os experimentos (./rbtree --experimentos)
make clean  # remove build/ e o executavel
```

## Padrao de codigo (opcional, recomendado)

O estilo e definido em `.clang-format` (formatacao) e `.clang-tidy` (regras de codigo).
Para usa-los, instale as ferramentas:

- Ubuntu/Debian: `sudo apt install clang-format clang-tidy`
- macOS: `brew install clang-format llvm`

Para conferir se estao instaladas: `clang-format --version` e `clang-tidy --version`.

### Como rodar

```sh
make format         # formata src/ e include/ (altera os arquivos)
make format-check   # so verifica a formatacao, sem alterar nada
make lint           # analise estatica com clang-tidy
```

Rode `make format` e `make lint` antes de abrir um commit.

## Regras principais

- Sem `(void)` em funcoes sem parametros: use `()`.
- `if` simples (sem `else`) cabe em uma linha, sem chaves: `if (!ok) return;`
- `if` com `else` sempre usa chaves.
- Sem nomes de variavel de uma letra (exceto contadores de laco como `i`, `j`).
- Nomes em `snake_case`; macros e constantes de enum em `MAIUSCULAS`.
