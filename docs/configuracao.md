# Configuração

## Docker Compose

O `docker-compose.yaml` define quatro serviços:

| Serviço | Imagem/build | Papel | Redes declaradas |
| --- | --- | --- | --- |
| `proxy` | `./proxy` | Executável C++ exposto em `3000:3000` | `public`, `private` |
| `node-01` | `./ServerTest` | Backend Express de demonstração | `private` |
| `node-02` | `./ServerTest` | Backend Express de demonstração | `private` |
| `node-03` | `./ServerTest` | Backend Express de demonstração | `private` |

Os três nós recebem a variável `NAME` correspondente e montam, em modo somente leitura, seu respectivo `index.html`. Atualmente, `server.js` responde texto diretamente e não lê esses arquivos HTML; as montagens não alteram a resposta de `GET /`.

O arquivo também declara publicação `3001:3000`, `3002:3000` e `3003:3000` para os nós. A publicação efetiva pode depender de contêineres já existentes e da versão do Compose; confira com `docker compose ps`.

## Backend do proxy

O único backend usado pelo executável é definido em `proxy/src/main.cpp`:

```cpp
const char* node = "172.25.0.3";
```

`BackendSocket::connect` sempre usa a porta 3000. Não há variável de ambiente, argumento de linha de comando ou arquivo de configuração lido pelo binário para substituir esses valores.

> [!WARNING]
> Não trate `proxy/src/config/ip_nodes.json` como configuração ativa: ele não é aberto nem analisado em nenhuma parte do código. Como `proxy/src/config/` está no `.gitignore`, esse arquivo também não faz parte do conteúdo rastreado do projeto.

## Backends de demonstração

`ServerTest/server.js` expõe apenas `GET /` e usa:

| Variável | Padrão | Efeito |
| --- | --- | --- |
| `NAME` | `servidor` | Texto da resposta e valor de `X-Servidor` |
| `PORT` | `3000` | Porta do Express |

Não há arquivo `.env`, schema de configuração ou parâmetros de balancer implementados.

## Limites de configuração atuais

- A porta pública do proxy é fixa em 3000.
- O backend é um IPv4 literal fixo e usa sempre a porta 3000.
- Prioridades presentes no JSON não têm efeito.
- Não existe configuração de timeout, tamanho de buffer, TLS, health check ou algoritmo.

**[CONFIRMAR]** Definir o formato de configuração versionado, o mecanismo de descoberta de serviços e como os valores serão passados ao binário.
