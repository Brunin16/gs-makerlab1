# 🛰️🦾 OrbitalFire — Braço Robótico de Coleta de Amostras (PBML)

**Disciplina:** Project-Based Maker Lab (PBML)
**Global Solution 2026 · 1º Semestre · Indústria Espacial**
**FIAP · Engenharia de Software · 4º Ano**

Braço robótico para **coleta de amostras em microgravidade** (Docking & Retrieval),
controlado por comandos via Monitor Serial. Faz parte da solução **OrbitalFire**:
na narrativa da missão, é o atuador que coleta amostras físicas durante a operação de
monitoramento orbital.

##  Integrantes 
- Bruno Eduardo Caputo Paulino — RM 558303

## Acesso ao simulador
- **Link público (Wokwi/Tinkercad):** https://wokwi.com/projects/466333078017508353
- O circuito já está pronto em `src/diagram.json` — no Wokwi, crie um projeto Arduino Uno,
  cole o conteúdo de `orbitalfire_arm.ino` no editor e o `diagram.json` na aba do diagrama.

## Guia de operação (comandos seriais)
Abra o **Monitor Serial** a 9600 baud e digite uma letra + Enter:

| Comando | Ação |
|---|---|
| `U` | Up — eleva o braço |
| `D` | Down — abaixa o braço |
| `O` | Open — abre a garra |
| `C` | Close — fecha a garra (captura a amostra) |
| `H` | Home — retorna à posição inicial |
| `S` | Status — imprime os ângulos atuais |

**LED de status:** aceso = garra fechada (segurando amostra); pisca = movimento em curso;
apagado = ocioso / garra aberta.

## Software de modelagem
Modelo 3D feito em **OpenSCAD** (`model/garra.scad`), totalmente paramétrico — todas as
dimensões (abertura, comprimento/largura dos dedos, espessura, encaixe do servo 9g) são
variáveis no topo do arquivo. Exportado em **STL** (`model/garra.stl`).

## Especificações técnicas
- **Alimentação:** fonte de bancada do simulador configurada em **5V** (servos SG90).
  Em montagem real, recomenda-se alimentar os servos por fonte externa 5–6V para não
  sobrecarregar o regulador do Arduino.
- **Pinagem (Arduino Uno):**
  - Pino **9** → sinal do servo do **braço** (elevação)
  - Pino **10** → sinal do servo da **garra** (abre/fecha)
  - Pino **7** → **LED de status** (em série com resistor de 220 Ω até o GND)
  - **5V / GND** → alimentação dos servos
- **Baud rate:** 9600

## Estrutura do repositório
```
orbitalfire-pbml/
├── src/
│   ├── orbitalfire_arm.ino   # firmware (comandos U/D/O/C/H/S + LED de status)
│   └── diagram.json          # circuito pronto para importar no Wokwi
├── model/
│   ├── garra.scad            # modelo 3D paramétrico (OpenSCAD)
│   └── garra.stl             # exportação universal (STL)
├── images/
│   ├── modelo_3d_iso.png     # render do modelo 3D
│   └── modelo_3d_frente.png
└── README.md
```
