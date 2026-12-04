# Solução de problemas

## `docker-buildx: no such file or directory`

O Docker Compose pode tentar usar Buildx ao executar `docker compose up --build`. Instale ou habilite o plugin Buildx da sua instalação Docker. Como alternativa temporária, use o builder clássico:

```bash
DOCKER_BUILDKIT=0 docker compose build
DOCKER_BUILDKIT=0 docker compose up
```

## `curl http://localhost:3000/` expira

Esse comportamento é esperado no estado atual em redes onde `172.25.0.3` não é um backend válido. O proxy usa esse IP fixo em `proxy/src/main.cpp`, enquanto os endereços de contêineres Compose são atribuídos dinamicamente. Além disso, o retorno de `connect` não é verificado antes da leitura do backend.

Faça o diagnóstico sem assumir que há balanceamento:

```bash
docker compose ps
docker compose logs --tail=100 proxy
docker compose exec -T node-01 node -e "const r=await fetch('http://127.0.0.1:3000/'); console.log(r.status); console.log(r.headers.get('x-servidor')); console.log((await r.text()).trim())"
```

O último comando valida o backend diretamente, não o proxy. A correção exige integrar descoberta/configuração de backend ao proxy; ela está no Roadmap.

## A segunda requisição não é atendida

O `main()` aceita uma conexão, chama `SocketsComunication::request`, fecha descritores e encerra o processo. O Compose usa `restart: always`, mas reiniciar o processo não garante disponibilidade contínua nem preserva conexões. Ainda não há loop de aceitação.

## Aviso do Node sobre módulo sem tipo

O `server.js` usa sintaxe de módulos ES, mas `ServerTest/package.json` não declara `"type": "module"`. O Node 22 pode avisar e reinterpretar o arquivo como módulo ES; o servidor ainda inicia. A definição explícita do tipo de módulo é uma melhoria pendente.

## Erro ao iniciar na porta 3000

Verifique se a porta já está ocupada antes de iniciar o Compose:

```bash
docker compose ps
ss -ltn '( sport = :3000 )'
```

Não há tratamento de erro de `bind` ou `listen` no proxy; se a porta não puder ser usada, o processo pode continuar com um descritor inválido. Libere a porta ou altere o código e o Compose de maneira consistente.

## O JSON de nós não tem efeito

`proxy/src/config/ip_nodes.json` não é consumido pelo binário e o diretório está ignorado pelo Git. Alterá-lo não muda o destino da conexão. Hoje, a única fonte do IP é o literal de `main.cpp`.
