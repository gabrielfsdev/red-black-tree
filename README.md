**Disciplina:** Algoritmos e Programação I (STCO01)

# **TRABALHO FINAL**

Implementação de **Árvore Flamenguista** em C/C++

## **1 Orientações Gerais**

- Grupos de até **2 pessoas**.
- Tema único: **Árvore Rubro-Negra (Red-Black Tree)**.
- Entrega de um **código-fonte** (repositório Git ou arquivo .zip) e uma **apresentação oral** (10–15 minutos + 5 minutos para perguntas).
- Entrega do código-fonte até 02/12 (via Moodle). Apresentações ocorrem nos dias 03-04/12.

### **Requisitos da Apresentação**

1. Descrição do problema e das propriedades da árvore rubro-negra.
2. Decisões de projeto: estrutura do nó, cores e ponteiro para o pai.
3. Explicação das rotações e dos casos de inserção/remoção.
4. Demonstração ao vivo do menu (inserção, busca, remoção, salvamento/carregamento).
5. Resultados experimentais: altura da árvore vs. ABB comum.

### **Requisitos do Código**

1. Linguagem: **C** ou **C++** puro (sem dependências). O uso de bibliotecas/algoritmos padrão da linguagem deve ser restrito ao máximo, de modo a manter a implementação independente.
2. Código **modularizado** (arquivos .h e .c/.cpp separados).
3. **Testes** para validar as operações.
4. **Menu interativo** padronizado (ver seção 5).
5. **Persistência** em arquivo binário (salvar e carregar).

- Este trabalho corresponde a **até 40%** da N2.
- Dúvidas específicas: enviar e-mail para o professor.

### **Critérios de Avaliação**

| **Critério** | **Peso** |
|---|---:|
| Corretude da implementação | 35% |
| Qualidade do código (legibilidade, modularização, testes) | 20% |
| Menu e persistência em arquivo binário | 15% |
| Experimentação e análise de resultados | 15% |
| Apresentação oral didática | 15% |

## **2 Descrição**

A **Árvore Rubro-Negra (Red-Black Tree)** é uma árvore binária de busca auto-balanceada que garante altura _O(log n)_ no pior caso. Nela, cada nó armazena uma cor (vermelho ou preto) e satisfaz cinco propriedades:

1. Todo nó é vermelho ou preto.
2. A raiz é sempre preta.
3. Toda folha (`NULL`) é preta.
4. Se um nó é vermelho, seus dois filhos são pretos (não há dois vermelhos consecutivos).
5. Todo caminho da raiz a uma folha contém o mesmo número de nós pretos (altura negra).

O trabalho consiste em implementar uma árvore rubro-negra completa em C/C++, com menu interativo e persistência em arquivo binário.

## **3 Estrutura de Dados**

### **Regras do menu:**

```c
enum Cor {
    VERMELHO,
    PRETO
};
```

```c
struct NoFLA {
    int chave;
    Cor cor;
    struct NoFLA *esq;
    struct NoFLA *dir;
    struct NoFLA *pai;
};
```

## **4 Operações Obrigatórias**

1. **Inserção** (`insert`): inserir um nó e corrigir as propriedades via rotações e recolorização.
2. **Busca** (`search`): buscar uma chave na árvore.
3. **Remoção** (`delete`): remover um nó e corrigir as propriedades.
4. **Rotações:** rotação à esquerda e rotação à direita.
5. **Percurso em-ordem:** imprimir as chaves em ordem crescente.
6. **Mínimo e Máximo:** encontrar o menor e o maior valor da árvore.
7. **Altura:** calcular a altura da árvore.
8. **Contagem de nós:** contar o número total de nós.
9. **Verificação:** verificar se a árvore satisfaz as 5 propriedades.
10. **Salvar em arquivo binário:** serializar a árvore para disco.
11. **Carregar de arquivo binário:** desserializar a árvore do disco.

### **Regras das opções do menu**

- **Opção 1:** ler uma chave inteira e inserir (avisar se já existe).
- **Opção 2:** ler uma chave e informar se foi encontrada.
- **Opção 3:** ler uma chave e remover (avisar se não existe).
- **Opção 4:** imprimir as chaves em ordem crescente (em-ordem).
- **Opção 5:** imprimir a árvore hierarquicamente (indentação), indicando a cor de cada nó (ex.: `50[P]`).
- **Opção 6:** exibir o menor e o maior valor da árvore.
- **Opção 7:** exibir a altura e o número de nós.
- **Opção 8:** verificar as 5 propriedades (informar se é válida).
- **Opção 9:** solicitar o nome do arquivo e salvar a árvore.
- **Opção 10:** solicitar o nome do arquivo e carregar a árvore.
- **Opção 0:** liberar a memória e encerrar o programa.

## **5 Menu Interativo Padronizado**

O programa deve apresentar o seguinte menu:

```text
===== ARVORE RUBRO-NEGRA =====

1. Inserir chave
2. Buscar chave
3. Remover chave
4. Exibir em-ordem
5. Exibir arvore (indentada)
6. Minimo e Maximo
7. Altura e numero de nos
8. Verificar propriedades
9. Salvar em arquivo binario
10. Carregar de arquivo binario
0. Sair

==============================
Escolha uma opcao:
```

## **6 Persistência em Arquivo Binário**

A árvore deve ser serializada em um **arquivo binário**, no formato de **pré-ordem**, com um marcador para nós vazios.

**Para cada nó, gravar:**

- `int chave`
- `int cor (0 = vermelho, 1 = preto)`

**Para cada nó vazio, gravar:**

- `int chave = -1 (marcador de NULL)`

A desserialização (leitura) deve reconstruir a árvore na mesma ordem. Os ponteiros para o pai devem ser recalculados após a leitura.

## **7 Experimentos Obrigatórios**

1. **Altura vs. ABB comum:** inserir N = 10³, 10⁴ e 10⁵ chaves em ordem crescente e decrescente. Comparar a altura da árvore rubro-negra com a de uma ABB simples. A rubro-negra deve manter altura _O(log n)_.

2. **Tempo de operações:** medir o tempo de inserção, busca e remoção para as mesmas instâncias. Comparar com a ABB simples.

3. **Número de rotações:** contar quantas rotações foram necessárias durante as inserções.

4. **Verificação:** para cada instância, verificar se as 5 propriedades são mantidas após todas as operações.

5. **Persistência:** salvar e carregar uma árvore com 10⁴ nós; verificar se a árvore carregada é idêntica à original (mesma em-ordem, mesma altura e mesmas cores).

## **8 Resultados Esperados**

Apresentar tabelas e gráficos:

- Altura média da rubro-negra vs. ABB para chaves em ordem crescente.
- Tempo de execução por operação (em µs) para cada N.
- Número de rotações por inserção (média).
- Taxa de sucesso na verificação das propriedades.

## **9 Referências Sugeridas**

1. Cormen, T. H. et al. *Introduction to Algorithms*. 3ª ed. MIT Press, 2009. (Capítulo 13: Red-Black Trees).

2. Sedgewick, R. *Algorithms in C*. 3ª ed. Addison-Wesley, 1998.

3. Guimarães, A. M. *Estruturas de Dados e Algoritmos*. Notas de aula.

4. Weiss, M. A. *Data Structures and Algorithm Analysis in C*. 2ª ed. Addison-Wesley, 1996.

5. Documentação C++ STL: `std::map` (implementação típica com rubro-negra).

---

**"A árvore rubro-negra é a prova de que é possível ter equilíbrio sem ser rígido."**

*Provérbio das Estruturas de Dados*
