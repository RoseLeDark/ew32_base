#include <ew32_base/osa/ew32_osa_spinlock.h>
#include "ew32_base/osa/ew32_osa_api.h"


#if EW32_LOGGING_LOCKAPI == EW32_LOGGING_LOCKAPI_ATOMIC

#include "ew32_base/ew32_error.h"

ew32_error_t ew32_osa_spinlock_init(ew32_spinlock_t *lock) {
     if (!lock) return EW32_DEVICE_ERROR_NULL;

    atomic_init(&lock->tk, EW32_SPINLOCK_INIT);
    lock->holder = EW32_TASK_T_NULL; 

    return EW32_ERROR_OK;
}

ew32_error_t ew32_osa_spinlock_lock_timeout_ex(ew32_spinlock_t *lock,
                                               ew32_osa_task_t ctask,
                                               ew32_i32_t x,
                                               ew32_i32_t ticks) {
    if (!lock || x == 0) {
        return EW32_DEVICE_ERROR_INVALID_ARG;
    }
    

    ew32_error_t _err = EW32_DEVICE_ERROR_TIMEOUT;
    ew32_ui32_t _start = (ew32_ui32_t)ew32_osa_getticks();
    ew32_bool_t _inf = (ticks < 0) ? ewTRUE : ewFALSE;

    while(true) {
        ew32_i32_t _expected = 0;
        if (atomic_compare_exchange_weak_explicit(
                &lock->tk,
                &_expected,
                x,
                memory_order_acquire,
                memory_order_relaxed)) {
            lock->holder = ctask;
            _err =  EW32_ERROR_OK;
            break;
        }
        if(ticks == 0 ) { 
            _err =    EW32_DEVICE_ERROR_TIMEOUT;
            break;
        }

        if(_inf == ewFALSE) {
            ew32_ui32_t _now = (ew32_ui32_t)ew32_osa_getticks();
            if ((_now - _start) >= (ew32_ui32_t)ticks) {
                _err =  EW32_DEVICE_ERROR_TIMEOUT;
                break;
            }
        }
    }
    
    return _err;
}

ew32_error_t ew32_osa_spinlock_unlock_ex(ew32_spinlock_t *lock, ew32_osa_task_t ctask, int x) {
    if (!lock || x == 0) {
        return EW32_DEVICE_ERROR_INVALID_ARG;
    }

    int current_owner = atomic_load_explicit(&lock->tk, memory_order_acquire);
    if (current_owner != x) {
        return EW32_DEVICE_ERROR_NOTALLOW;
    }

    /* Optionaler Zusatzcheck auf den Task-Kontext, falls ctask gesetzt ist */
    if (lock->holder != EW32_TASK_T_NULL && ctask != EW32_TASK_T_NULL && lock->holder != ctask) {
        return EW32_DEVICE_ERROR_NOTALLOW;
    }

    lock->holder = EW32_TASK_T_NULL;
    atomic_store_explicit(&lock->tk, 0, memory_order_release);
    return EW32_ERROR_OK;
}


ew32_bool_t ew32_osa_spinlock_is_locked(const ew32_spinlock_t *lock) {
    if (!lock) {
        return ewFALSE;
    }
    return atomic_load_explicit(&lock->tk, memory_order_acquire) != 0 ? ewTRUE : ewFALSE;
}

ew32_i32_t ew32_osa_spinlock_token(const ew32_spinlock_t *lock) {
    if (!lock) {
        return 0;
    }
    return atomic_load_explicit(&lock->tk, memory_order_acquire);
}

ew32_osa_task_t ew32_osa_spinlock_holder(const ew32_spinlock_t *lock) {
    if (!lock) {
        return (ew32_osa_task_t)0;
    }
    return lock->holder;
}

ew32_error_t ew32_osa_spinlock_force_reset(ew32_spinlock_t *lock) {
    if (!lock) {
        return EW32_DEVICE_ERROR_INVALID_ARG;
    }

    lock->holder = (ew32_osa_task_t)0;
    atomic_store_explicit(&lock->tk, 0, memory_order_release);
    return EW32_ERROR_OK;
}

#endif