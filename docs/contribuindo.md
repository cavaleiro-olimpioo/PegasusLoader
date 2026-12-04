# Como contribuir

Obrigado por ajudar a evoluir o PegasusLoader. O projeto está em desenvolvimento ativo e ainda não possui suíte de testes nem arquitetura de plugins para algoritmos; mudanças pequenas e verificáveis são especialmente valiosas.

## Antes de começar

1. Leia o [Roadmap no README](../README.md#roadmap) e verifique as issues existentes.
2. Para mudanças de arquitetura, abra uma issue antes de implementar. A configuração de nós e a abstração de algoritmos ainda precisam de definição.
3. Crie uma branch com um nome objetivo, por exemplo `fix/backend-connect`.

## Desenvolvimento local

Compile o proxy pelo comando real do Dockerfile:

```bash
cd proxy
g++ -std=c++20 -O2 -Wall -Wextra -o proxy src/main.cpp src/util/SocketAuxiliar.cpp src/net/SocketsComunication.cpp src/net/sockets/MainSocket.cpp src/net/sockets/ClientSocket.cpp src/net/sockets/BackendSocket.cpp -lcurl
```

Valide também o build de contêineres:

```bash
cd ..
docker compose build
```

Se a sua instalação não tiver Buildx, use a alternativa em [instalação](instalacao.md#em-instalações-docker-sem-buildx).

## Checklist para pull requests

- [ ] A mudança é pequena e tem escopo claro.
- [ ] O comando de compilação do proxy continua passando com `-Wall -Wextra`.
- [ ] O build do Compose foi validado quando a alteração afeta contêineres.
- [ ] A documentação foi atualizada junto com mudanças de comportamento.
- [ ] Arquivos de build, segredos e dependências instaladas não foram incluídos indevidamente.
- [ ] Limitações conhecidas não foram apresentadas como funcionalidades concluídas.

## Diretrizes para o balancer

Antes de adicionar um algoritmo, proponha e alinhe:

- uma interface ou contrato para seleção de backend;
- uma fonte de nós versionada e realmente lida pelo binário;
- tratamento para lista vazia e backend indisponível;
- um teste reproduzível que demonstre a seleção;
- a seção correspondente em [algoritmos de balanceamento](algoritmos-de-balanceamento.md).

Não existe hoje uma interface extensível implementada; não acople um novo algoritmo ao arquivo vazio sem essa discussão.

## Reportando problemas

Inclua o sistema operacional, versões de Docker/Compose ou `g++`, o comando executado, saída relevante e o resultado de `docker compose ps`. Nunca publique senhas, tokens ou dados privados em issues.
