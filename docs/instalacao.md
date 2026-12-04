# Instalação

## Pré-requisitos

- Docker Engine e Docker Compose v2 para o ambiente completo.
- Linux ou ambiente compatível com sockets POSIX para executar o binário nativamente.
- Para compilação nativa: `g++` com suporte a C++20 e a biblioteca de desenvolvimento do libcurl.

As imagens do repositório usam `debian:bookworm` para o proxy e `node:22-alpine` para os serviços de demonstração.

## Com Docker Compose

```bash
git clone https://github.com/cavaleiro-olimpioo/PegasusLoader.git
cd PegasusLoader
docker compose up --build
```

Em outro terminal, valide um backend de demonstração:

```bash
docker compose exec -T node-01 node -e "const r=await fetch('http://127.0.0.1:3000/'); console.log(r.status); console.log(r.headers.get('x-servidor')); console.log((await r.text()).trim())"
```

Para encerrar os serviços:

```bash
docker compose down
```

> [!WARNING]
> `docker compose down` remove os contêineres e redes criados pelo projeto. Não o execute em uma instalação que você precise preservar sem revisar antes o estado com `docker compose ps`.

## Em instalações Docker sem Buildx

Se `docker compose up --build` acusar que o plugin `docker-buildx` não foi encontrado, instale/habilite o Buildx da sua distribuição ou use o modo de build clássico:

```bash
DOCKER_BUILDKIT=0 docker compose build
DOCKER_BUILDKIT=0 docker compose up
```

## Compilação nativa do proxy

O comando abaixo é o mesmo declarado no estágio de build de `proxy/Dockerfile`:

```bash
cd proxy
g++ -std=c++20 -O2 -Wall -Wextra -o proxy src/main.cpp src/util/SocketAuxiliar.cpp src/net/SocketsComunication.cpp src/net/sockets/MainSocket.cpp src/net/sockets/ClientSocket.cpp src/net/sockets/BackendSocket.cpp -lcurl
./proxy
```

O processo fica aguardando um cliente TCP na porta 3000. Antes de usá-lo, ajuste e valide o backend em `src/main.cpp`; o literal atual é `172.25.0.3`.

**[CONFIRMAR]** Ainda não há instrução nativa reproduzível para uma configuração de backend válida, porque os IPs de Docker são dinâmicos e a lista em `src/config/ip_nodes.json` não é consumida pelo código.
