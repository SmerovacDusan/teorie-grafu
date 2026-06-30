# Simulátor síťového protokolu IS-IS
## Úvod
Tento CLI program slouží jako jednoduchý simulátor síťového protokolu IS-IS (Intermediate System to Intermediate System).

IS-IS je link-state routovací protokol používaný v IP sítích, původně navržený pro OSI model a později rozšířený i pro IP (IPv4 i IPv6 jako Integrated IS-IS). Funguje tak, že routery (tzv. Intermediate Systems) si mezi sebou vyměňují informace o stavu svých linek pomocí LSP (Link-State Packets) a každý router si vytváří vlastní mapu topologie sítě.

Na základě této mapy pak pomocí SPF (Shortest Path First, Dijkstrův algoritmus) počítá nejkratší cesty k ostatním sítím. IS-IS je známý svou škálovatelností a efektivitou, proto se často používá v sítích poskytovatelů internetu a páteřních sítích.

Protokol je hierarchický – rozděluje síť do oblastí (Level 1 a Level 2), což pomáhá omezit rozsah směrovacích informací a zlepšuje stabilitu i výkon (v tomto programu nejsou oblasti implementovány).

Pracuje s touto topologií (neorientovaným grafem):
```
R1 ----- R2
|        |
|        |
R3 ----- R4
 \      /
  \    /
    R5
```

**Program využívá:**
- Dijkstrův algoritmus pro výpočet nejkratší cesty
- Objektově orientované programování pro škálovatelnost programu
- Menu pro výběr možností:
```
=====================
 IS-IS SIMULÁTOR
=====================
1 - Zobraz topologii
2 - Zobraz routing tabulku routerů
3 - Přerušit spojení
4 - Obnovit spojení
5 - Nové náhodné ceny
6 - Nejkratší cesta mezi routery
0 - Konec
```

## Spuštění
### Linux/Mac/WSL
```bash
# Kompilace
g++ main.cpp Network.cpp Router.cpp Link.cpp Dijkstra.cpp -o is-is-simulator

# Spuštění
./is-is-simulator
```

### Windows(MinGW)
```bash
# Kompilace
g++ main.cpp Network.cpp Router.cpp Link.cpp Dijkstra.cpp -o is-is-simulator.exe

# Spuštění
is-is-simulator.exe
```

## Funkce
### 1 - Zobraz topologii
Zobrazí jednotlivá spojení routerů včetně cen.

Například:

```
============================
      TOPOLOGIE SÍTĚ
============================

Router R1
 -> R2  cost: 17
 -> R3  cost: 16

Router R2
 -> R1  cost: 17
 -> R4  cost: 4

Router R3
 -> R1  cost: 16
 -> R4  cost: 14
 -> R5  cost: 4

Router R4
 -> R2  cost: 4
 -> R3  cost: 14
 -> R5  cost: 10

Router R5
 -> R3  cost: 4
 -> R4  cost: 10
```

### 2 - Zobraz routing tabulku routerů
Zobrazí zjednodušenou routovací tabulku vybraného routeru, tak jak by se s tím mohl setkat síťový administrátor při nastavování/troubleshootingu.

Například:
```
Volba: 2
Zadej router (1-5): 3

Router R3
Destination	Next Hop	Cost
R1		    R1		    16
R2		    R4		    18
R4		    R4		    14
R5		    R5		    4
```
### 3 - Přerušit spojení
Přerušení spojení mezi dvěma routery pro simulaci výpadku a nutnosti přepočítat routovací tabulku.

Například (původní routovací tabulka před výpadkem je výše):
```
Volba: 3
Zadej 2 routery (např. 1 3): 1 3

Cesta R1 <-> R3 byla odpojena.

=====================
 IS-IS SIMULÁTOR
=====================
1 - Zobraz topologii
2 - Zobraz routing tabulku routerů
3 - Přerušit spojení
4 - Obnovit spojení
5 - Nové náhodné ceny
6 - Nejkratší cesta mezi routery
0 - Konec
Volba: 2
Zadej router (1-5): 3

Router R3
Destination	Next Hop	Cost
R1		    R4		    35
R2		    R4		    18
R4		    R4		    14
R5		    R5		    4
```
### 4 - Obnovit spojení
Obnoví přerušené spojení, znovu dojde k přepočítání routovací tabulky.

Například:
```
Volba: 4
Zadej 2 routery (např. 1 3): 1 3

Cesta R1 <-> R3 byla obnovena.

=====================
 IS-IS SIMULÁTOR
=====================
1 - Zobraz topologii
2 - Zobraz routing tabulku routerů
3 - Přerušit spojení
4 - Obnovit spojení
5 - Nové náhodné ceny
6 - Nejkratší cesta mezi routery
0 - Konec
Volba: 2
Zadej router (1-5): 3

Router R3
Destination	Next Hop	Cost
R1		    R1		    16
R2		    R4		    18
R4		    R4		    14
R5		    R5		    4
```
### 5 - Nové náhodné ceny
Náhodně vygeneruje nové ceny spojení.
```
Volba: 5

===Nové ceny cest===
R1 <-> R2=17
R1 <-> R3=11
R2 <-> R4=9
R3 <-> R4=15
R3 <-> R5=19
R4 <-> R5=5
```
### 6 - Nejkratsi cesta mezi routery
Uživatel vybere počáteční a koncový router. Vypočítá se nejkratší cesta a vypíše se celková cena a routery, přes které se projde. 
```
Volba: 6
Start router: 1
Cil router: 5

========================
NEJKRATŠÍ CESTA
========================
Cena: 30
Trasa: R1 -> R3 -> R5
```
### 0 - Konec
Ukončí program