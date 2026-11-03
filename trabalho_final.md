

<!-- Start of picture text -->
COMPUTACAO<br><!-- End of picture text -->



**Disciplina** Algoritmos e Programac¸ ˜ao I (STCO01) **N´ıvel de Ensino** Bacharelado em Sistemas da Informac¸ ˜ao (SIN) **Per´ıodo / Ano** 2º / 2026 **Professor(a)** S´avio S. Dias 

# **TRABALHO FINAL** 

Implementac¸ ˜ao de **Arvore**<sup>**´**</sup> **Flamenguista** em C/C++ 



<!-- Start of picture text -->
=pAX<br>mane”<br><!-- End of picture text -->

## **1 Orientac¸ ˜oes Gerais** 

- Grupos de at´e **2 pessoas** . 

- Tema ´unico: **Arvore**<sup>**´**</sup> **Rubro-Negra (Red-Black Tree)** . 

- Entrega de um **c´odigo-fonte** (reposit´orio Git ou arquivo .zip) e uma **apresentac¸ ˜ao oral** (10–15 minutos + 5 minutos para perguntas). 

- Entrega do c´odigo-fonte at´e 02/12 (via moodle). Apresentac¸ ˜oes ocorrem nos dias 03-04/12. 

3. Explicac¸ ˜ao das rotac¸ ˜oes e dos casos de inserc¸ ˜ao/remoc¸ ˜ao. 

4. Demonstrac¸ ˜ao ao vivo do menu (inserc¸ ˜ao, busca, remoc¸ ˜ao, salvamento/carregamento). 

5. Resultados experimentais: altura da ´arvore vs. ABB comum. 

### **Requisitos do C´odigo** 

   1. Linguagem: **C** ou **C++** puro (sem dependˆencias). O uso de bibliotecas/algoritmos padr˜ao da linguagem devem ser restritos ao m´aximo, de modo a manter a implementac¸ ˜ao independente. 

   2. C´odigo **modularizado** (arquivos .h e .c/.cpp separados). 

   3. **Testes** para validar as operac¸ ˜oes. 

   4. **Menu interativo** padronizado (ver sec¸ ˜ao 4). 

   5. **Persistˆencia** em arquivo bin´ario (salvar e carregar). 

- Este trabalho corresponde a **at´e 40%** da N2. 

- D´uvidas espec´ıficas: enviar e-mail para o professor. 

### **Crit´erios de Avaliac¸ ˜ao** 

|**Crit´erio**|**Peso**|
|---|---|
|Corretude da implementac¸ ˜ao|35%|
|Qualidade<br>do<br>c´odigo<br>(legibilidade,<br>modularizac¸ ˜ao, testes)|20%|
|Menu<br>e<br>persistˆencia<br>em<br>arquivo<br>bin´ario|15%|
|Experimentac¸ ˜ao e an´alise de resulta-<br>dos|15%|
|Apresentac¸ ˜ao oral did´atica|15%|



### **Requisitos da Apresentac¸ ˜ao** 

1. Descric¸ ˜ao do problema e das propriedades da ´arvore rubro-negra. 

2. Decis˜oes de projeto: estrutura do n´o, cores, ponteiro para o pai. 

## **2 Descric¸ ˜ao** 

A **´Arvore Rubro-Negra (Red-Black Tree)** ´e uma ´arvore bin´aria de busca auto-balanceada que garante altura _O_ (log _n_ ) no pior caso. Nela, cada n´o armazena uma cor (vermelho ou preto) e satisfaz cinco propriedades: 

1. Todo n´o ´e vermelho ou preto. 

2. A raiz ´e sempre preta. 

3. Toda folha ( `NULL` ) ´e preta. 

4. Se um n´o ´e vermelho, seus dois filhos s˜ao pretos (n˜ao h´a dois vermelhos consecutivos). 

5. Todo caminho da raiz a uma folha cont´em o mesmo n´umero de n´os pretos (altura negra). 

O trabalho consiste em implementar uma ´arvore rubro-negra completa em C/C++, com menu interativo e persistˆencia em arquivo bin´ario. 

**Trabalho Final** 



<!-- Start of picture text -->
INSTITUTO DE<br>MATEMATICA E<br>COMPUTACAO,<br><!-- End of picture text -->



## **3 Estrutura de Dados** 

### **Regras do menu:** 

```
enumCor{VERMELHO,PRETO};
```

```
structNoFLA{
intchave;
Corcor;
structNoFLA*esq;
structNoFLA*dir;
structNoFLA*pai;
```

```
};
```

## **4 Operac¸ ˜oes Obrigat´orias** 

1. **Inserc¸ ˜ao** ( `insert` ): inserir um n´o e corrigir as propriedades via rotac¸ ˜oes e recolorizac¸ ˜ao. 

2. **Busca** ( `search` ): buscar uma chave na ´arvore. 

3. **Remoc¸ ˜ao** ( `delete` ): remover um n´o e corrigir as propriedades. 

4. **Rotac¸ ˜oes** : `rotacao` ~~`e`~~ `squerda` e `rotacao` ~~`d`~~ `ireita` . 

5. **Percurso em-ordem** : imprimir as chaves em ordem crescente. 

6. **M´ınimo e M´aximo** : encontrar o menor e o maior valor da ´arvore. 

7. **Altura** : calcular a altura da ´arvore. 

8. **Contagem de n´os** : contar o n´umero total de n´os. 

9. **Verificac¸ ˜ao** : verificar se a ´arvore satisfaz as 5 propriedades. 

10. **Salvar em arquivo bin´ario** : serializar a ´arvore para disco. 

11. **Carregar de arquivo bin´ario** : desserializar a ´arvore do disco. 

- **Opc¸ ˜ao 1:** ler uma chave inteira e inserir (avisar se j´a existe). 

- **Opc¸ ˜ao 2:** ler uma chave e informar se foi encontrada. 

- **Opc¸ ˜ao 3:** ler uma chave e remover (avisar se n˜ao existe). 

- **Opc¸ ˜ao 4:** imprimir as chaves em ordem crescente (em-ordem). 

- **Opc¸ ˜ao 5:** imprimir a ´arvore hierarquicamente (indentac¸ ˜ao), indicando a cor de cada n´o (ex: `50[P]` ). 

- **Opc¸ ˜ao 6:** exibir o menor e o maior valor da ´arvore. 

- **Opc¸ ˜ao 7:** exibir a altura e o n´umero de n´os. 

- **Opc¸ ˜ao 8:** verificar as 5 propriedades (informar se ´e v´alida). 

- **Opc¸ ˜ao 9:** solicitar o nome do arquivo e salvar a ´arvore. 

- **Opc¸ ˜ao 10:** solicitar o nome do arquivo e carregar a ´arvore. 

- **Opc¸ ˜ao 0:** liberar a mem´oria e encerrar programa. 

## **5 Menu Interativo Padronizado** 

## **6 Persistˆencia em Arquivo Bin´ario** 

O programa deve apresentar o seguinte menu: 

```
=====ARVORERUBRO-NEGRA=====
```

`1. Inserir chave` 

A ´arvore deve ser serializada em um **arquivo bin´ario** no formato de **pr´e-ordem** , com um marcador para n´os vazios. Formato: 

`2. Buscar chave` 

`3. Remover chave` 

`4. Exibir em-ordem` 

`5. Exibir arvore (indentada)` 

`6. Minimo e Maximo` 

`7. Altura e numero de nos` 

`8. Verificar propriedades` 

```
Paracadano,gravar:
```

      - `int chave` 

      - `int cor (0 = vermelho, 1 = preto)` 

   - `Para cada no vazio, gravar:` 

      - `int chave = -1 (marcador de NULL)` 

`9. Salvar em arquivo binario` 

`10. Carregar de arquivo binario` 

`0. Sair` 

```
==============================
```

```
Escolhaumaopcao:
```

A desserializac¸ ˜ao (leitura) deve reconstruir a ´arvore na mesma ordem. Os ponteiros para o pai devem ser recalculados ap´os a leitura. 

2 

**Trabalho Final** 



<!-- Start of picture text -->
INSTITUTO DE<br>MATEMATICA E<br>COMPUTACAO,<br><!-- End of picture text -->



## **7 Experimentos Obrigat´orios** 

1. **Altura vs. ABB comum:** insira _N_ = 10<sup>3</sup> _,_ 10<sup>4</sup> _,_ 10<sup>5</sup> chaves em ordem crescente e decrescente. Compare a altura da rubro-negra com a de uma ABB simples. A rubro-negra deve manter altura _O_ (log _n_ ). 

2. **Tempo de operac¸ ˜oes:** mec¸a o tempo de inserc¸ ˜ao, busca e remoc¸ ˜ao para as mesmas instˆancias. Compare com a ABB simples. 

3. **N´umero de rotac¸ ˜oes:** conte quantas rotac¸ ˜oes foram necess´arias durante as inserc¸ ˜oes. 

4. **Verificac¸ ˜ao:** para cada instˆancia, verifique se as 5 propriedades s˜ao mantidas ap´os todas as operac¸ ˜oes. 

5. **Persistˆencia:** salve e carregue uma ´arvore com 10<sup>4</sup> n´os; verifique que a ´arvore carregada ´e idˆentica `a original (mesma em-ordem, mesma altura, mesmas cores). 

## **8 Resultados Esperados** 

Apresentar tabelas e gr´aficos: 

- Altura m´edia da rubro-negra vs. ABB para chaves em ordem crescente. 

- Tempo de execuc¸ ˜ao por operac¸ ˜ao (em _µs_ ) para cada _N_ . 

- N´umero de rotac¸ ˜oes por inserc¸ ˜ao (m´edia). 

- Taxa de sucesso na verificac¸ ˜ao das propriedades. 

## **9 Referˆencias Sugeridas** 

1. Cormen, T. H. et al. _Introduction to Algorithms_ . 3ª ed. MIT Press, 2009. (Cap´ıtulo 13: RedBlack Trees) 

2. Sedgewick, R. _Algorithms in C_ . 3ª ed. AddisonWesley, 1998. 

3. Guimar˜aes, A. M. _Estruturas de Dados e Algoritmos_ . Notas de aula. 

4. Weiss, M. A. _Data Structures and Algorithm Analysis in C_ . 2ª ed. Addison-Wesley, 1996. 

5. Documentac¸ ˜ao C++ STL: `std::map` (implementac¸ ˜ao t´ıpica com rubro-negra). 

```
A´arvorerubro-negra´eaprovade
que´eposs´ıvelterequil´ıbriosem
```

`ser r´ıgido.` **Prov´erbio dos Estruturas de Dados** 

3 

