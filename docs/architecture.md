# Architecture

The project separates product code from platform code.

- `app/`: product startup and orchestration.
- `components/`: reusable product modules.
- `bsp/`: board-specific hardware support.
- `simulator/`: PC simulator entry points.
- `firmware/`: target firmware entry points.

Dependency direction:

```text
app
  -> components
    -> platform interfaces
      -> bsp implementations
```

