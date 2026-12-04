# Guia de uso

## 1. Suba o ambiente de demonstração

```bash
docker compose up --build
```

O Compose inicia `proxy`, `node-01`, `node-02` e `node-03`. Confira o estado em outro terminal:

```bash
docker compose ps
```

## 2. Verifique um backend conhecido

```bash
docker compose exec -T node-01 node -e "const r=await fetch('http://127.0.0.1:3000/'); console.log(r.status); console.log(r.headers.get('x-servidor')); console.log((await r.text()).trim())"
```

Resultado esperado:

```text
200
node-01
Bem-vindo! Você está no node-01
```

## 3. Teste a porta do proxy com cautela

O Compose publica a porta 3000 do proxy. O seguinte comando exercita o caminho de entrada real:

```bash
curl -i --max-time 5 http://localhost:3000/
```

No código atual, o resultado esperado **não é uma resposta HTTP garantida**. A conexão pode expirar porque o backend está fixado em `172.25.0.3` e não há validação do resultado de `connect`. Isso é uma limitação conhecida, não um exemplo de balanceamento.

## 4. Consulte logs

```bash
docker compose logs --tail=100 proxy
docker compose logs --tail=100 node-01
```

O proxy só escreve mensagens no erro de leitura; os serviços Express registram a porta ao iniciar.

## 5. Pare o ambiente

```bash
docker compose down
```

Veja [instalação](instalacao.md) para a observação de segurança sobre a remoção de contêineres e redes.

> [!NOTE]
> O proxy aceita uma única conexão e depois termina. Em um ambiente com `restart: always`, o Docker pode iniciá-lo novamente, mas isso não substitui um loop de servidor implementado.
