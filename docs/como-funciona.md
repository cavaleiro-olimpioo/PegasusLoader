# Como funciona

## Escopo atual

O executável `proxy` implementa um ciclo único: abre uma porta TCP, aceita um cliente, abre uma conexão para um backend definido no código, retransmite uma leitura de cada lado e encerra os descritores. Não há loop para a próxima conexão, análise HTTP, descoberta de serviços ou seleção dinâmica de nó.

```mermaid
flowchart TD
    A[main.cpp] --> B[MainSocket::connect\ncria, associa e escuta em :3000]
    B --> C[ClientSocket::connect\naccept de um cliente]
    C --> D{Ponto de seleção\nde algoritmo/backend}
    D -. Estado atual: não existe seleção .-> E[const char* node =\n172.25.0.3]
    D -. Novos algoritmos entram aqui\nquando houver integração .-> F[MainBalancer / RoundRobin\n[CONFIRMAR]]
    E --> G[BackendSocket::connect\nconecta em :3000]
    G --> H[SocketsComunication::request]
    H --> I[read cliente até 1023 bytes]
    I --> J[SocketAuxiliar::write_all\npara backend]
    J --> K[read backend até 1023 bytes]
    K --> L[SocketAuxiliar::write_all\npara cliente]
    L --> M[close dos três descritores]
```

O losango no diagrama representa o local arquitetural onde uma seleção deveria ocorrer: logo após aceitar o cliente e antes de `BackendSocket::connect`. No código atual ele não existe como chamada; `main.cpp` define diretamente `const char* node = "172.25.0.3"`.

> [!WARNING]
> `MainBalancer.cpp` e `RoundRobin.cpp` não são incluídos no comando de compilação do `proxy/Dockerfile`. O `MainBalancer` também não é incluído por `main.cpp`. Logo, nenhum algoritmo de balanceamento participa da execução atual.

## Comunicação de rede

`MainSocket` cria um socket IPv4 TCP (`AF_INET`, `SOCK_STREAM`), associa-o a todas as interfaces e escuta na porta 3000 com fila de 10 conexões. `ClientSocket` executa um único `accept`.

`SocketsComunication::request` lê uma vez do cliente e uma vez do backend. `SocketAuxiliar::write_all` tenta enviar todos os bytes recebidos, repetindo `write` quando necessário. Por fim, `main` fecha os descritores de backend, servidor e cliente.

Isso permite explicar a intenção de proxy TCP, mas não garante uma ponte HTTP completa: cabeçalhos e corpo podem ultrapassar o buffer, conexões persistentes não são mantidas e erros de conexão não são propagados adequadamente.

## Topologia de demonstração

O `docker-compose.yaml` declara um proxy nas redes `public` e `private` e três nós Express apenas na rede `private`. Cada nó executa `ServerTest/server.js` e responde a `GET /` com um texto e o cabeçalho `X-Servidor`.

O Compose declara a publicação de `3000` para o proxy e `3001`, `3002` e `3003` para os nós. A ligação efetiva do backend, porém, continua sendo responsabilidade do IP fixo no C++; os nomes de serviço `node-01`, `node-02` e `node-03` não são consumidos pelo proxy.

## Como adicionar um algoritmo novo

Não há interface, classe-base, registro ou ponto de extensão implementado para algoritmos. Portanto, ainda não existe um procedimento de extensão que seja seguro documentar como API.

**[CONFIRMAR]** A abstração pretendida para algoritmos (por exemplo, uma interface que receba os nós e devolva um backend) e o formato definitivo da configuração de nós precisam ser definidos antes de implementar novos algoritmos. Use o modelo em [algoritmos-de-balanceamento.md](algoritmos-de-balanceamento.md) quando essa base existir.
