# Game data (text)

Text sources of the game's DataTables: faults, parts, upgrades, scales. One file per table, organized by system:

```
Data/<System>/<Name>.json   ↔   Content/Silicate/Data/DT_<Name>
```

Each file matches an `F...Row` struct in `Source/Silicate/`. Agents edit these files; the editor reimports them (auto-reimport enabled in `Config/DefaultEditor.ini`). See [docs/conventions.md](../docs/conventions.md#data-data).

Empty for now: the first tables arrive with the prototype (M1).
