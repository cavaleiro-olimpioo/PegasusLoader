# Referência técnica

## Executável do proxy

| Arquivo | Símbolo | Responsabilidade atual |
| --- | --- | --- |
| `proxy/src/main.cpp` | `main()` | Orquestra uma única conexão do cliente até um backend IPv4 fixo e fecha os descritores. |
| `proxy/src/net/sockets/MainSocket.cpp` | `MainSocket::connect()` | Cria socket TCP IPv4, faz `bind` em `INADDR_ANY:3000` e `listen(10)`. |
| `proxy/src/net/sockets/ClientSocket.cpp` | `ClientSocket::connect()` | Executa um `accept` no descritor do servidor. |
| `proxy/src/net/sockets/BackendSocket.cpp` | `BackendSocket::connect(const char*)` | Cria socket TCP IPv4 e solicita conexão na porta 3000 do IP recebido. |
| `proxy/src/net/SocketsComunication.cpp` | `SocketsComunication::request(int, int)` | Lê uma vez do cliente, envia ao backend, lê uma vez a resposta e a envia ao cliente. |
| `proxy/src/util/SocketAuxiliar.cpp` | `SocketAuxiliar::write_all(int, const char*, size_t)` | Repete `write` até enviar todos os bytes ou encontrar um erro. |

### Contrato efetivo de comunicação

`SocketsComunication::request` aloca dois buffers de 1.024 bytes e passa `sizeof(buffer) - 1` para `read`. Em consequência, cada leitura processa no máximo 1.023 bytes e adiciona terminador nulo apenas para uso local. Os bytes reenviados são a quantidade retornada por `read`, não o terminador.

Não há framing de protocolo, parsing de HTTP, streaming, timeout, TLS ou suporte documentado a múltiplas requisições.

## Balanceador

| Arquivo | Estado |
| --- | --- |
| `proxy/src/balancer/MainBalancer.cpp` | Classe com `typeBalancer` e método vazio `initializationBalancer()`. Não é compilada nem chamada. |
| `proxy/src/balancer/types/RoundRobin.cpp` | Arquivo vazio. |

Não há API pública de balanceamento.

## Serviço de demonstração

| Arquivo | Rota/comportamento |
| --- | --- |
| `ServerTest/server.js` | `GET /` responde `Bem-vindo! Você está no <NAME>\n` e define `X-Servidor: <NAME>`. |
| `ServerTest/package.json` | Declara `express` com faixa `^5.3.0`. |
| `ServerTest/Dockerfile` | Parte de `node:22-alpine`, executa `npm install` e inicia `node server.js`. |

## Build

O `proxy/Dockerfile` produz um binário chamado `proxy` em um estágio Debian Bookworm com `g++`, `libcurl4-openssl-dev` e `-std=c++20`; a imagem final usa `debian:bookworm-slim` e `libcurl4`.

Embora o comando de link passe `-lcurl`, o código-fonte atual não chama a API do libcurl.

## Arquivos sem integração ativa

- `agent/Dockerfile` contém apenas `FROM` e não é um Dockerfile construível.
- `proxy/src/config/ip_nodes.json` é local/ignorado e não é lido pelo binário.
- As páginas em `ServerTest/node-*/index.html` são montadas nos contêineres, mas a rota Express envia texto em vez desses arquivos.
