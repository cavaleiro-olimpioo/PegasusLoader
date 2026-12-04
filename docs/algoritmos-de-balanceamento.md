# Algoritmos de balanceamento

## Estado atual

Não há algoritmo ativo no binário do PegasusLoader. O diretório `proxy/src/balancer/` contém o esqueleto `MainBalancer.cpp`, e `proxy/src/balancer/types/RoundRobin.cpp` está vazio. Nenhum dos dois arquivos integra o comando de compilação ou é chamado por `main.cpp`.

| Algoritmo | Status | Descrição | Quando usar |
| --- | --- | --- | --- |
| Round-robin | 🚧 Em desenvolvimento | Estrutura reservada, sem implementação executável. | Ainda não aplicável. |
| &nbsp; | 🚧 Em breve | &nbsp; | &nbsp; |
| &nbsp; | 🚧 Em breve | &nbsp; | &nbsp; |

> [!NOTE]
> Esta página é o modelo oficial para documentar algoritmos futuros. Não marque um algoritmo como disponível antes de ele ser compilado, selecionado pelo proxy e coberto por um exemplo verificável.

---

## Round-robin

**Status:** 🚧 Em desenvolvimento

### Como funciona

O comportamento esperado de round-robin é alternar o próximo backend entre os nós elegíveis a cada seleção. Essa regra **não está implementada** no código atual: `RoundRobin.cpp` não contém código e `main.cpp` conecta sempre ao literal `172.25.0.3`.

### Quando usar

Quando todos os backends forem equivalentes e houver uma lista de nós confiável e atualizada. No PegasusLoader atual, ainda não é possível configurá-lo ou usá-lo.

### Configuração

Não há configuração funcional. O arquivo local `proxy/src/config/ip_nodes.json` enumera IPs e prioridades, mas não é lido pelo executável e está sob um caminho ignorado pelo Git.

### Exemplo

Não existe exemplo executável de round-robin no repositório. Um exemplo deverá ser incluído somente após demonstrar, com requisições sucessivas, a alternância de nós e a integração pelo proxy.

### Limitações

- Não há implementação nem integração ao binário.
- Não há interface de algoritmos ou registro de estratégias.
- Não há leitura da lista de nós, health checks ou sincronização de estado.
- O proxy atual processa apenas uma conexão antes de encerrar.

---

## Modelo para um novo algoritmo

Copie esta seção e preencha todas as partes ao adicionar um algoritmo.

```md
## [Nome do algoritmo]

**Status:** 🚧 Em desenvolvimento | ✅ Disponível

### Como funciona

Explique a regra de escolha, o estado mantido e o que acontece quando não há nó elegível.

### Quando usar

Descreva o perfil de tráfego, os pré-requisitos e os casos em que não é indicado.

### Configuração

Documente somente chaves e arquivos realmente consumidos pelo binário, com valores padrão e validações.

### Exemplo

Inclua um comando reproduzível do repositório e a saída esperada.

### Limitações

Liste limites de concorrência, afinidade, health checks, falhas e dados ainda não suportados.
```
