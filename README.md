<div align="center">
  <img src="assets/Logo2-DR9R2mXe.png" alt="Logo do PegasusLoader" width="280">

  <h1>PegasusLoader</h1>

  <a href="https://en.cppreference.com/w/cpp/20"><img src="https://img.shields.io/badge/C%2B%2B-20-00599C?logo=cplusplus&logoColor=white" alt="C++20"></a>
  <a href="LICENSE"><img src="https://img.shields.io/badge/license-MIT-22c55e" alt="Licença MIT"></a>
  <img src="https://img.shields.io/badge/status-em%20desenvolvimento%20ativo-f59e0b" alt="Em desenvolvimento ativo">
</div>

> A logo `Logo2-DR9R2mXe.png` foi escolhida por ter uma composição mais compacta para o cabeçalho.

**PegasusLoader** é um protótipo em C++ de proxy TCP reverso para Linux, acompanhado de três serviços Express usados como ambiente de demonstração. O código atual aceita uma conexão na porta 3000 e implementa a tentativa de encaminhar uma única requisição a um backend definido no código.

> [!WARNING]
> O projeto está em desenvolvimento ativo e **não está pronto para produção**. A seleção de backend é fixa, o fluxo de proxy não concluiu no ambiente Compose validado e não há algoritmo de balanceamento funcional integrado.

## Por que usar o PegasusLoader?

- Para acompanhar uma base pequena e direta de sockets POSIX aplicada a um proxy TCP.
- Para experimentar uma topologia Docker Compose com proxy e backends isolados em rede privada.
- Para contribuir com a evolução do projeto rumo a um balanceador configurável.

## Funcionalidades atuais

- 🌐 Escuta TCP em `0.0.0.0:3000`.
- ↔️ Implementa o fluxo de encaminhamento de uma requisição e uma resposta, em buffers de até 1.023 bytes úteis.
- 🐳 Sobe um proxy e três serviços de demonstração com Docker Compose.
- 🧪 Oferece um endpoint Express de exemplo que identifica o nó respondente pelo cabeçalho `X-Servidor`.

## Instalação e uso rápido

Pré-requisitos: Docker Engine com Docker Compose v2. Para compilação local, são necessários `g++` com C++20 e `libcurl` de desenvolvimento.

```bash
git clone https://github.com/cavaleiro-olimpioo/PegasusLoader.git
cd PegasusLoader
docker compose up --build
```

O atalho existente no repositório executa `git pull` e o mesmo comando de Compose:

```bash
bash start.sh
```

Veja instruções, limitações atuais e a alternativa para instalações Docker sem Buildx em [docs/instalacao.md](docs/instalacao.md).

## Exemplo real de uso

Após subir os serviços, o backend de demonstração pode ser consultado de dentro do seu contêiner:

```bash
docker compose exec -T node-01 node -e "const r=await fetch('http://127.0.0.1:3000/'); console.log(r.status); console.log(r.headers.get('x-servidor')); console.log((await r.text()).trim())"
```

Saída esperada:

```text
200
node-01
Bem-vindo! Você está no node-01
```

Esse é um teste real do serviço `ServerTest`; ele não valida o encaminhamento pelo proxy. No estado atual, `curl http://localhost:3000/` pode aguardar até expirar porque o proxy tenta alcançar o IP fixo `172.25.0.3`, que não é configurado pelo Compose de forma estável. Consulte [solução de problemas](docs/solucao-de-problemas.md).

## Stack e tecnologias

| Tecnologia | Uso no projeto |
| --- | --- |
| C++20 | Implementação do processo de proxy e sockets POSIX |
| Sockets POSIX | Escuta, aceitação e comunicação TCP |
| Docker / Docker Compose | Build e orquestração dos serviços |
| Debian Bookworm | Imagens de build e execução do proxy |
| Node.js 22 Alpine | Imagem dos backends de demonstração |
| Express 5.3.0 | Endpoint HTTP de demonstração |
| libcurl | Dependência de link do binário do proxy |

## Algoritmos de balanceamento

| Algoritmo | Status | Descrição | Quando usar |
| --- | --- | --- | --- |
| Round-robin | 🚧 Em desenvolvimento | Há um arquivo-reserva em `proxy/src/balancer/types/RoundRobin.cpp`, mas ele está vazio e não é chamado nem compilado. | Ainda não aplicável. |
| &nbsp; | 🚧 Em breve | &nbsp; | &nbsp; |
| &nbsp; | 🚧 Em breve | &nbsp; | &nbsp; |

Não existe hoje um algoritmo de balanceamento disponível. O plano reutilizável e o estado exato do round-robin estão em [docs/algoritmos-de-balanceamento.md](docs/algoritmos-de-balanceamento.md).

## Arquitetura atual

```mermaid
flowchart LR
    C[Cliente TCP/HTTP] -->|porta 3000| P[Proxy C++\nMainSocket / ClientSocket]
    P -->|IP fixo 172.25.0.3:3000| B[Backend único selecionado no código]
    B -->|resposta| P
    P -->|resposta| C

    subgraph Demo[Ambiente de demonstração Docker Compose]
      N1[node-01: Express]
      N2[node-02: Express]
      N3[node-03: Express]
    end

    P -. rede privada .-> N1
    P -. rede privada .-> N2
    P -. rede privada .-> N3
```

O arquivo `proxy/src/config/ip_nodes.json` existe apenas no diretório de trabalho ignorado pelo Git e não é lido pelo binário. Ele não altera o backend usado pelo proxy.

## Estrutura de pastas

```text
PegasusLoader/
├── assets/                 # Logos do projeto
├── proxy/                  # Proxy C++ e Dockerfile correspondente
│   └── src/
│       ├── balancer/       # Estruturas ainda não integradas de balanceamento
│       ├── net/            # Comunicação e sockets TCP
│       └── util/           # Escrita integral em socket
├── ServerTest/             # Servidor Express e páginas de demonstração
├── agent/                  # Dockerfile incompleto, sem uso pelo Compose
├── docs/                   # Documentação técnica
├── docker-compose.yaml     # Topologia de demonstração
└── start.sh                # Atualiza o Git e inicia o Compose
```

## Roadmap

- [ ] Integrar a configuração de nós ao binário, sem IP fixo.
- [ ] Implementar e conectar o round-robin ao fluxo de seleção de backend.
- [ ] Definir uma abstração estável para novos algoritmos.
- [ ] Atender conexões e requisições de forma contínua.
- [ ] Tratar erros de `bind`, `listen`, `accept` e `connect`.
- [ ] Adicionar testes automatizados, observabilidade e verificações de saúde.
- [ ] Validar suporte a requisições/respostas maiores e ao protocolo HTTP completo.

## Documentação

- [Como funciona](docs/como-funciona.md)
- [Instalação](docs/instalacao.md)
- [Configuração](docs/configuracao.md)
- [Guia de uso](docs/guia-de-uso.md)
- [Referência técnica](docs/referencia.md)
- [Algoritmos de balanceamento](docs/algoritmos-de-balanceamento.md)
- [Solução de problemas](docs/solucao-de-problemas.md)
- [Como contribuir](docs/contribuindo.md)

## Como contribuir

Contribuições são bem-vindas. Leia o [guia de contribuição](docs/contribuindo.md), abra uma issue para discutir mudanças maiores e envie um pull request pequeno, testável e focado.

## Licença e contato

Distribuído sob a [licença MIT](LICENSE). Para dúvidas, bugs e sugestões, use as [issues do repositório](https://github.com/cavaleiro-olimpioo/PegasusLoader/issues).
