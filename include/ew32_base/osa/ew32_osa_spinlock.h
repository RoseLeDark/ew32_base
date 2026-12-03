/*
 * SPDX-License-Identifier: EUPL-1.2
 *
 * Copyright (c) 2026 Amber-Sophia "RoseLeBlood" Schröck (gender:divers dey/deren )
 *
 * This file is part of ew32_devm.
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the European Union Public Licence (EUPL),
 * version 1.2 or (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 *
 * You should have received a copy of the European Union Public Licence
 * along with this program. If not, see:
 * https://joinup.ec.europa.eu/collection/eupl/eupl-text-eupl-12
 */

#pragma once

#include "ew32_osa_api.h"
#include <stdatomic.h>

#define EW32_SPINLOCK_INIT     0
#define EW32_SPINLOCK_TOKEN    47836983

#define ew32_osa_token_spinlock_lock(spin,tk,ticks)   ew32_osa_spinlock_lock_ex((spin), ew32_osa_task_current(EW32_NO), (tk), (ticks))
#define ew32_osa_token_spinlock_unlock(spin,tk)       ew32_osa_spinlock_unlock_ex((spin), ew32_osa_task_current(EW32_NO), (tk))
#define ew32_osa_token_spinlock_trylock(spin,tk)      ew32_osa_spinlock_lock_ex((spin), ew32_osa_task_current(EW32_NO), (tk), 0)

#define ew32_osa_spinlock_lock(spin,ticks) ew32_osa_spinlock_lock_ex((spin), ew32_osa_task_current(EW32_NO), EW32_SPINLOCK_TOKEN, (ticks))
#define ew32_osa_spinlock_unlock(spin)     ew32_osa_spinlock_unlock_ex((spin), ew32_osa_task_current(EW32_NO), EW32_SPINLOCK_TOKEN)
#define ew32_osa_spinlock_trylock(spin)    ew32_osa_spinlock_lock_ex((spin), ew32_osa_task_current(EW32_NO), EW32_SPINLOCK_TOKEN, 0)


EW32_BEGIN_HEADER

typedef struct {
    atomic_int tk;       
    ew32_osa_task_t holder; 
} ew32_spinlock_t;

ew32_error_t    ew32_osa_spinlock_init(ew32_spinlock_t *lock);

ew32_error_t    ew32_osa_spinlock_lock_ex(ew32_spinlock_t *lock,
                                          ew32_osa_task_t ctask,
                                          ew32_i32_t tk,
                                          ew32_i32_t ticks);

ew32_error_t    ew32_osa_spinlock_unlock_ex(ew32_spinlock_t *lock, 
                                            ew32_osa_task_t ctask, 
                                            ew32_i32_t tk);

/* Nicht-blockierende Hilfsfunktionen für Diagnose, Treiber-Status und ISR/Polling */
ew32_bool_t     ew32_osa_spinlock_is_locked(const ew32_spinlock_t *lock);
ew32_i32_t      ew32_osa_spinlock_token(const ew32_spinlock_t *lock);
ew32_osa_task_t ew32_osa_spinlock_holder(const ew32_spinlock_t *lock);
ew32_error_t    ew32_osa_spinlock_force_reset(ew32_spinlock_t *lock);

EW32_END_HEADER

