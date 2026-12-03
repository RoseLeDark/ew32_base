# ew32_base

`ew32_base` is a portable C/C++ core foundation library designed for embedded SoCs. It currently builds on top of Arduino while preparing direct integration with native SDKs such as ESP-IDF (ESP32) and the RP2350 SDK/API, using compile-time flags (`-DEW32_PLATFORM=...`) to abstract platform differences cleanly.

Target platforms must support C atomics (`stdatomic.h`) and FreeRTOS, which the OS Abstraction Layer (OSA) builds upon. Currently, ESP32 and RP2350 are under active development.

## Architecture Overview

- **Portable Types (`ew32_types.h`)**: Fixed-width and domain types (`ew32_ui8_t`..`ew32_ui64_t`, `ew32_i8_t`..`ew32_i64_t`, `ew32_bool_t`, `ew32_error_t`, `ew32_ticks_t`, `ew32_file_t`, `ew32_devid_t`), C/C++ linkage macros (`EW32_BEGIN_HEADER`, `EW32_END_HEADER`), and compiler attributes (`EW32_WEAK`, `EW32_PACKED`, etc.).
- **Build Configuration (`ew32_config.h`)**: Compile-time selection of platform targets (`EW32_PLATFORM`), log levels, handler counts, and synchronization backends.
- **OS Abstraction Layer (`ew32_base/osa/*`)**: OS-neutral interfaces (`ew32_osa_api.h`) over FreeRTOS and C atomics, including token-based spinlocks (`ew32_osa_spinlock.h`) with tick-based timeouts.
- **Logging (`ew32_logging.h`)**: Variadic logging macros (`ew32_logging_debug`, `ew32_logging_info`, `ew32_logging_warn`, `ew32_logging_error`, `ew32_logging_critical`) filtered at compile time by `EW32_LOGGING_MIN_LEVEL`, supporting multiple handlers and atomic or mutex locking.

## Platform Requirements & Roadmap

- **Requirements**: C atomic operations (`stdatomic.h`) and FreeRTOS.
- **Current State**: Arduino-based foundation in place; ESP32 and RP2350 support actively in development.
- **Planned Direction**: Direct native SDK backends (such as ESP-IDF for ESP32 and the native RP2350 API) selected via `EW32_PLATFORM` and mirrored in the OSA layer.

## Spinlocks (`ew32_osa_spinlock.h`)

- **Owner Token & Task Tracking**: Tracks both an atomic token (`tk`) and the acquiring task (`holder`) so only matching release calls unlock the spinlock.
- **Tick Timeouts**: `ticks < 0` (such as `EW32_INFINITY`) blocks/spins indefinitely, `ticks == 0` performs an immediate non-blocking check, and `ticks > 0` waits up to the given number of ticks.
- **Non-ISR Usage**: Intended for non-ISR contexts; use ISR-safe synchronization primitives where interrupt-context locking is required.

## Installation (PlatformIO)

```ini
[env:soc_target]
platform = ...
board = ...
framework = arduino
lib_deps =
    [https://github.com/RoseLeDark/ew32_base.git](https://github.com/RoseLeDark/ew32_base.git)
build_flags =
    -DEW32_PLATFORM=1
    -DEW32_DEBUG=1

```

## Basic Usage

```c
#include "ew32_base/ew32_logging.h"
#include "ew32_base/osa/ew32_osa_spinlock.h"

static ew32_spinlock_t g_lock;

static ew32_i8_t console_log_handler(ew32_ui8_t level, const char* tag, const char* text) {
    (void)level;
    printf("[%s] %s\n", tag, text);
    return 0;
}

void app_init(void) {
    ew32_osa_spinlock_init(&g_lock);
    ew32_logging_init_ex(console_log_handler, EW32_LOGGING_MIN_LEVEL, EW32_LOGGING_LEVEL_CRITICAL, EW32_INFINITY);

    if (ew32_osa_spinlock_lock(&g_lock, 100) == EW32_OK) {
        ew32_logging_info("APP", "Lock acquired (value=%d)", 42);
        ew32_osa_spinlock_unlock(&g_lock);
    }
}

```

## License

Licensed under the **European Union Public Licence v1.2 (EUPL-1.2)**. See `LICENSE` for details.

```

```