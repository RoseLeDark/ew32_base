# Changelog

## Version 0.6.4
### Added
- **Token-based Spinlock API (`ew32_base/osa/ew32_osa_spinlock.h`):**
  - Added owner-token validation (`ew32_i32_t tk`) alongside task-holder tracking (`ew32_osa_task_t holder`) so only the acquiring token/context can release a lock.
  - Added tick-based timeout support (`ticks < 0` / `EW32_INFINITY` for blocking spin, `ticks == 0` for non-blocking check, `ticks > 0` for tick-bounded wait).
  - Added `ew32_osa_spinlock_lock_ex` and `ew32_osa_spinlock_unlock_ex` core functions plus convenience macros:
    - Token-specific: `ew32_osa_token_spinlock_lock(spin, tk, ticks)`, `ew32_osa_token_spinlock_unlock(spin, tk)`, `ew32_osa_token_spinlock_trylock(spin, tk)`
    - Default-token (`EW32_SPINLOCK_TOKEN`): `ew32_osa_spinlock_lock(spin, ticks)`, `ew32_osa_spinlock_unlock(spin)`, `ew32_osa_spinlock_trylock(spin)`
  - Added non-blocking inspection and recovery helpers: `ew32_osa_spinlock_is_locked`, `ew32_osa_spinlock_token`, `ew32_osa_spinlock_holder`, and `ew32_osa_spinlock_force_reset`.
- **Header Linkage Macros (`ew32_base/ew32_types.h`):**
  - Added `EW32_BEGIN_HEADER` and `EW32_END_HEADER` to standardize `extern "C"` header guards across C and C++ builds.
- **Variadic Logging Macros (`ew32_base/ew32_logging.h`):**
  - Added `__VA_ARGS__` support directly to `ew32_logging_debug`, `ew32_logging_info`, `ew32_logging_warn`, `ew32_logging_error`, and `ew32_logging_critical`.

### Changed
- **Unified Logging API (`ew32_base/ew32_logging.h`):**
  - Renamed logging entry points to match the `ew32_` naming convention:
    - `xewLoggingInitEx` -> `ew32_logging_init_ex(handle, minLevel, maxLevel, timeout)` (now supports configurable lock acquisition timeout in ticks)
    - `xewLoggingSerial` -> `ew32_logging_send`
    - `xewSetLoggingLevel` -> `ew32_logging_set_level`
    - `xewGetLoggingLevel` -> `ew32_logging_get_level`
    - `xewLoggingDebug` / `xewLoggingInfo` / `xewLoggingWarning` / `xewLoggingError` / `xewLoggingCritical` -> `ew32_logging_debug` / `ew32_logging_info` / `ew32_logging_warn` / `ew32_logging_error` / `ew32_logging_critical`
  - Added `ew32_logging_init` convenience macros defaulting `minLevel` to `EW32_LOGGING_MIN_LEVEL`.
- **Spinlock API Naming & Signature (`ew32_base/osa/ew32_osa_spinlock.h`):**
  - Updated `ew32_osa_spinlock_init` to return `ew32_error_t`.
  - Standardized all spinlock macros under the `ew32_osa_` prefix to clearly indicate OSA layer ownership.
- **Core Type Definitions (`ew32_base/ew32_types.h`):**
  - Adjusted `ew32_file_t` and `ew32_devid_t` width scaling based on `EW32_MAX_OPEN_FILES`.

### Removed
- **Legacy Spinlock Macros:** Removed unprefixed `ew32_spinlock_{init, lock, unlock}` compatibility macros.
- **Legacy Logging Macros:** Removed `xewLogging*` and single-argument `xewLogging*1` macros in favor of variadic `ew32_logging_*` macros.

### Warning / Notes
- **Breaking API Changes (0.5.01 -> 0.6.4):**
  - Update all spinlock calls to `ew32_osa_spinlock_*` or `ew32_osa_token_spinlock_*` and supply a tick timeout (`EW32_INFINITY` for blocking behavior).
  - Spinlocks are strictly intended for **non-ISR** contexts; for ISR-safe synchronization, use the `ew32_osa_smph_*_isr` semaphore API.
  - Update all logging calls from `xewLogging*` to `ew32_logging_*`.
  - Note: Check `ew32_logging_init` macro definitions in `ew32_logging.h` if using both 2-argument and 3-argument variants, as C preprocessor macros do not overload by argument count.
---

## Version 0.5.1
### Add
- Add new Types and remove bugs in osa level in rpi core task init system 
- Add ew32_version.h and ew32_types.h

!! PLEASE UPDATE TO VERSION 0.5.01 !!
---
## 
## Version 0.4.51
### Changed
- Spinlock is now in osa, "ew32_base/osa/ew32_osa_spinlock.h" rema,e functions ew32_osa_spinlock_{init, lock, unlock} add defines for old api name 
- rename "ew32_base/osa/ew32_api.h" to "ew32_base/osa/ew32_osa_api.h"

---
## Version 0.4.0

### Changed
- Change the ew32_api system. ew32_task rename to ew32_osa_task_... and the semaphore api ew32_mutex to ew32_osa_smph_ .. 
- Changed the API for creating a semaphore type from `ew32_semaphore_create(TYPE)` to:
   - `ew32_semaphore_t ew32_osa_smph_mutex_create();`
   - `ew32_semaphore_t ew32_osa_smph_binary_create();`
   - `ew32_semaphore_t ew32_osa_smph_counting_create(uint32_t baseCount, uint32_t startCount);`
   
### Add
- Add Operationg System API (OSA) - see directory ew32_base/include/ew32_base/osa/ew32_api.h:
   - This file include the right header for used platform
- Add typedef `ew32_bool_t` with ewTRUE : 1 and ewFALSE : 0
- Add OSA Platform FreeRTOS with CriticalSection, Yield, Delay, Interrupt cli / sli system
- Add API for recursive mutex:
   - `ew32_osa_smph_recursive_create();`
   - `ew32_osa_smph_recursive_lock(ew32_semaphore_t handle, int32_t timeout);`
   - `ew32_osa_smph_recursive_unlock(ew32_semaphore_t handle);`
- Add to semph stack the function `ew32_osa_smph_owner(SMPHORE)` return `ewTRUE (1)` when the current task owner of this lock is.

## Remove
- Remove old api configs
   - `EW32_PLATFORM_TAKSAPI_TIMER`               
   - `EW32_PLATFORM_TAKSAPI_ASYNC` - raspberry pi pico used `EW32_PLATFORM_TAKSAPI_RTOS`  with sub platform config              


## Version 0.3.2

### Add
add `EW32_PLATFORM_ARDUINO_ESP32` to `ew32_config.h` (board esp32)
add `EW32_LOGGING_MIN_LEVEL` to `ew32_config.h`:
   - when build with ``build_flag = ... -D_DEBUG=1`` then set `EW32_LOGGING_MIN_LEVEL` to `EW32_LOGGING_LEVEL_DEBUG`
   - without `-D_DEBUG=1`  then set `EW32_LOGGING_MIN_LEVEL` to `EW32_LOGGING_LEVEL_WARNING`

### Changed
changed `EW32_PLATFORM_STM32` from 3 to 4
changed `EW32_PLATFORM_RPPICO` from 4 to 5 

---

## Version 0.3.0

### Added
add ew32_spinlock atomic spinlock handling 
add example in `example/arduino.cpp`
add Changelog

### Change
change logging, this used now atomic lock or mutex see `ew32_config.h`
update version to 0.3.0

---

## Version 0.2.0

### Added
Add `EW32_LOGGING_NUMOFHANDLER` to the `ew32_config.h`. 
Add `EW32_LOGGING_LOCK_API` to the `ew32_config.h`. 

### Change
Remove the ew32 semaphore bug
The logging api can now add more as one handle for logging and is locked with atomics or mutex see `EW32_LOGGING_LOCK_API` 

---
## Version 0.1.5
### Added
Added `ew32_config.h` and added the `ew32_task.freertos` API from ew32_devm - this api is common and will be used in all ew32 libarys



---

## Version 0.0.2
First public version



