# Scavenger Hunt Game - Visual Flow Diagrams

## Main Game Loop Flowchart

```
    ┌─────────────────┐
    │   START GAME    │
    └─────────┬───────┘
              │
              ▼
    ┌─────────────────┐
    │ Initialize World│
    │  - Load data    │
    │  - Set mode     │
    │  - Create player│
    └─────────┬───────┘
              │
              ▼
    ┌─────────────────┐ ◄─────────────────────────┐
    │ Display Current │                           │
    │   Location      │                           │
    │  - Description  │                           │
    │  - Items        │                           │
    │  - Exits        │                           │
    │  - Available    │                           │
    │    Clues        │                           │
    └─────────┬───────┘                           │
              │                                   │
              ▼                                   │
    ┌─────────────────┐                           │
    │ Get User Input  │                           │
    │  - Read command │                           │
    │  - Parse tokens │                           │
    └─────────┬───────┘                           │
              │                                   │
              ▼                                   │
    ┌─────────────────┐                           │
    │ Process Command │                           │
    └─────────┬───────┘                           │
              │                                   │
              ▼                                   │
         ┌─────────┐                              │
         │Command  │                              │
         │Type?    │                              │
         └────┬────┘                              │
              │                                   │
    ┌─────────┼─────────┬─────────┬──────────┐    │
    ▼         ▼         ▼         ▼          ▼    │
┌───────┐ ┌────────┐ ┌─────┐ ┌─────────┐ ┌──────┐ │
│ MOVE  │ │ SOLVE  │ │TAKE │ │  HINT   │ │OTHER │ │
└───┬───┘ └───┬────┘ └──┬──┘ └────┬────┘ └──┬───┘ │
    │         │         │         │         │     │
    ▼         ▼         ▼         ▼         ▼     │
┌───────┐ ┌────────┐ ┌─────┐ ┌─────────┐ ┌──────┐ │
│Move   │ │Check   │ │Add  │ │Show     │ │Show  │ │
│Player │ │Answer  │ │To   │ │Hint     │ │Help/ │ │
│       │ │        │ │Inv  │ │-Points  │ │Score │ │
└───┬───┘ └───┬────┘ └──┬──┘ └────┬────┘ └──┬───┘ │
    │         │         │         │         │     │
    └─────────┼─────────┼─────────┼─────────┘     │
              │         │         │               │
              ▼         ▼         ▼               │
    ┌─────────────────────────────────────────────┐ │
    │         Update Game State                   │ │
    │  - Apply rewards/penalties                  │ │
    │  - Update locations/inventory               │ │
    │  - Increment counters                       │ │
    └─────────┬───────────────────────────────────┘ │
              │                                     │
              ▼                                     │
    ┌─────────────────┐                             │
    │ Check Victory   │                             │
    │  Conditions     │                             │
    └─────────┬───────┘                             │
              │                                     │
              ▼                                     │
         ┌─────────┐                                │
         │Victory  │                                │
         │or       │ ──No───────────────────────────┘
         │Defeat?  │
         └────┬────┘
              │
             Yes
              ▼
    ┌─────────────────┐
    │ Display Final   │
    │    Results      │
    │  - Score        │
    │  - Statistics   │
    │  - Time taken   │
    └─────────┬───────┘
              │
              ▼
    ┌─────────────────┐
    │    END GAME     │
    └─────────────────┘
```

## Command Processing Flow

```
    ┌─────────────────┐
    │ Raw Input Text  │
    │ "take gold key" │
    └─────────┬───────┘
              │
              ▼
    ┌─────────────────┐
    │   Tokenize      │
    │ ["take","gold", │
    │      "key"]     │
    └─────────┬───────┘
              │
              ▼
    ┌─────────────────┐
    │ Identify Base   │
    │   Command       │
    │   "take"        │
    └─────────┬───────┘
              │
              ▼
         ┌─────────┐
         │Command  │
         │Routing  │
         └────┬────┘
              │
    ┌─────────┼─────────┬─────────┬──────────┐
    ▼         ▼         ▼         ▼          ▼
┌─────────┐ ┌────────┐ ┌─────────┐ ┌────────┐ ┌─────────┐
│Movement │ │  Item  │ │  Clue   │ │ Hint   │ │Display/ │
│Handler  │ │Handler │ │ Handler │ │Handler │ │Control  │
└────┬────┘ └───┬────┘ └────┬────┘ └───┬────┘ └────┬────┘
     │          │           │          │           │
     ▼          ▼           ▼          ▼           ▼
┌─────────┐ ┌────────┐ ┌─────────┐ ┌────────┐ ┌─────────┐
│Check    │ │Find    │ │Parse    │ │Find    │ │Execute  │
│Exit     │ │Item    │ │Clue ID  │ │Current │ │Display  │
│Valid    │ │by Name │ │&Answer  │ │Clue    │ │Function │
└────┬────┘ └───┬────┘ └────┬────┘ └───┬────┘ └────┬────┘
     │          │           │          │           │
     ▼          ▼           ▼          ▼           ▼
┌─────────┐ ┌────────┐ ┌─────────┐ ┌────────┐ ┌─────────┐
│Update   │ │Update  │ │Check    │ │Show    │ │Return   │
│Player   │ │Inv &   │ │Answer & │ │Hint &  │ │Status   │
│Location │ │Location│ │Apply    │ │Deduct  │ │Message  │
│         │ │        │ │Rewards  │ │Points  │ │         │
└─────────┘ └────────┘ └─────────┘ └────────┘ └─────────┘
```

## Data Structure Relationships

```
    ┌─────────────────────────────────────────────────────────┐
    │                        WORLD                            │
    │  ┌─────────────┐  ┌─────────────┐  ┌─────────────┐     │
    │  │ LOCATIONS[] │  │   ITEMS[]   │  │   CLUES[]   │     │
    │  └─────────────┘  └─────────────┘  └─────────────┘     │
    │           │                │                │           │
    │           ▼                ▼                ▼           │
    │  ┌─────────────┐  ┌─────────────┐  ┌─────────────┐     │
    │  │   Location  │  │    Item     │  │    Clue     │     │
    │  │  - exits[]  │  │  - type     │  │  - state    │     │
    │  │  - items[]  │  │  - value    │  │  - deps[]   │     │
    │  │  - clues[]  │  │  - unlock   │  │  - rewards[]│     │
    │  └─────────────┘  └─────────────┘  └─────────────┘     │
    │           │                                             │
    │           ▼                                             │
    │  ┌─────────────────────────────────────────────────────┤
    │  │                   PLAYER                            │
    │  │  ┌─────────────┐  ┌─────────────┐  ┌─────────────┐ │
    │  │  │current_loc  │  │ inventory[] │  │   stats     │ │
    │  │  │     id      │  │             │  │  - score    │ │
    │  │  └─────────────┘  └─────────────┘  │  - moves    │ │
    │  │                                    │  - hints    │ │
    │  │                                    └─────────────┘ │
    │  └─────────────────────────────────────────────────────┤
    └─────────────────────────────────────────────────────────┘
```

## State Transition Diagram

```
    ┌─────────────┐
    │ GAME_MENU   │
    └──────┬──────┘
           │ new/load
           ▼
    ┌─────────────┐ ────save───┐
    │             │            │
    │ GAME_PLAYING│ ◄──resume───┤
    │             │            │
    └──────┬──────┘            │
           │                   │
    ┌──────┼──────┐            │
    │      │      │            │
    ▼      ▼      ▼            │
┌─────┐┌─────┐┌──────┐    ┌────────┐
│WIN  ││LOSE ││PAUSE │    │ PAUSED │
└─────┘└─────┘└──┬───┘    └───┬────┘
                 │            │
                 └────────────┘
```

## Clue Dependency System

```
    Clue A (Riddle)
         │
         ▼ (solves to)
    Item: Ancient Key
         │
         ▼ (unlocks)
    Location: Secret Room
         │
         ▼ (contains)
    Clue B (Cipher) ──┐
         │            │
         ▼            ▼
    Item: Gold       Clue C
                  (Combination)
                       │
                       ▼
                  Final Treasure
```

## Movement System Flow

```
    ┌─────────────────┐
    │ Player Command  │
    │ "go north"      │
    └─────────┬───────┘
              │
              ▼
    ┌─────────────────┐
    │ Parse Direction │
    │ north → EXIT_N  │
    └─────────┬───────┘
              │
              ▼
    ┌─────────────────┐
    │ Check Current   │
    │ Location Exits  │
    └─────────┬───────┘
              │
              ▼
         ┌─────────┐
         │ Exit    │ ──No──┐
         │Exists?  │       │
         └────┬────┘       │
              │Yes         │
              ▼            ▼
    ┌─────────────────┐ ┌──────────────┐
    │ Check if Exit   │ │ Display      │
    │ is Locked       │ │ "No exit"    │
    └─────────┬───────┘ └──────────────┘
              │
              ▼
         ┌─────────┐
         │ Locked? │ ──Yes──┐
         └────┬────┘        │
              │No           │
              ▼             ▼
    ┌─────────────────┐ ┌──────────────┐
    │ Move Player to  │ │ Check for    │
    │ New Location    │ │ Required Key │
    └─────────┬───────┘ └──────┬───────┘
              │                │
              ▼                ▼
    ┌─────────────────┐ ┌──────────────┐
    │ Discover New    │ │ Has Key?     │
    │ Location        │ └──────┬───────┘
    └─────────┬───────┘        │
              │            ┌───┴───┐
              ▼            ▼       ▼
    ┌─────────────────┐ ┌────┐ ┌──────┐
    │ Display New     │ │Yes │ │ No   │
    │ Location        │ └─┬──┘ └──┬───┘
    └─────────────────┘   │       │
                          ▼       ▼
                      ┌────────┐ ┌──────────┐
                      │ Unlock │ │ Display  │
                      │ & Move │ │ "Locked" │
                      └────────┘ └──────────┘
```

This visual representation complements the design specification and provides clear diagrams for understanding the game's architecture and flow.