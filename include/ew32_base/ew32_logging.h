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

#include <stdint.h>
#include "ew32_config.h"
#include "ew32_types.h"

#if EW32_LOGGING_MIN_LEVEL <= EW32_LOGGING_LEVEL_DEBUG
#define ew32_logging_debug(tag, text, ...) \
    ew32_logging_send(EW32_LOGGING_LEVEL_DEBUG, (tag), (text), ##__VA_ARGS__)
#else

#define ew32_logging_debug(tag, text, ...)
#endif

#if EW32_LOGGING_MIN_LEVEL <= EW32_LOGGING_LEVEL_INFO
#define ew32_logging_info(tag, text, ...) \
    ew32_logging_send(EW32_LOGGING_LEVEL_INFO, (tag), (text), ##__VA_ARGS__)
#else

#define ew32_logging_info(tag, text, ...)
#endif

#if EW32_LOGGING_MIN_LEVEL <= EW32_LOGGING_LEVEL_WARNING
#define ew32_logging_warn(tag, text, ...) \
    ew32_logging_send(EW32_LOGGING_LEVEL_WARNING, (tag), (text), ##__VA_ARGS__)
#else
#define ew32_logging_warn(tag, text, ...)
#endif

#if EW32_LOGGING_MIN_LEVEL <= EW32_LOGGING_LEVEL_ERROR
#define ew32_logging_error(tag, text, ...) \
    ew32_logging_send(EW32_LOGGING_LEVEL_ERROR, (tag), (text), ##__VA_ARGS__)
#else
#define ew32_logging_error(tag, text, ...)
#endif

#if EW32_LOGGING_MIN_LEVEL <= EW32_LOGGING_LEVEL_CRITICAL
#define ew32_logging_critical(tag, text, ...) \
    ew32_logging_send(EW32_LOGGING_LEVEL_CRITICAL, (tag), (text), ##__VA_ARGS__)
#else
#define ew32_logging_critical(tag, text, ...)
#endif



#define ew32_logging_initx(HANDLE, MAXLEVEL, TICKS_TIMEOUT) \
    ew32_logging_init_ex( (HANDLE), EW32_LOGGING_MIN_LEVEL, (MAXLEVEL), TICKS_TIMEOUT)

#define ew32_logging_init(HANDLE, MAXLEVEL) \
    ew32_logging_init_ex( (HANDLE), EW32_LOGGING_MIN_LEVEL, (MAXLEVEL), EW32_INFINITY)

EW32_BEGIN_HEADER

typedef int8_t (* logging_handler)(ew32_ui8_t level, const char* tag, const char* text);

// return the number of the new handler, or -1 if no more handlers can be added
ew32_i8_t ew32_logging_init_ex(logging_handler handle, ew32_ui8_t minLevel, ew32_ui8_t maxLevel, ew32_i32_t timeout);
/**
 * Zentrale Logging-Funktion.
 * 
 * @param tag   Kategorisierung oder Modul-Name (TAG)
 * @param text  Zu loggender Text (Null-terminiert)
 * @param level Log-Level des Eintrags (z.B. EW32_LOGGING_LEVEL_INFO)
 * @return      0 bei Erfolg, Fehlercode ungleich 0 bei Fehlschlag
 */
ew32_i8_t ew32_logging_send(ew32_ui8_t level, const char* tag, const char* text, ...);

/**
 * Setzt das minimale globale Log-Level. Eintrags-Level unterhalb
 * dieses Wertes werden verworfen.
 * 
 * @param level Das minimale auszugebende Log-Level
 * @return      0 bei Erfolg, Fehlercode ungleich 0 bei Fehlschlag
 */
void ew32_logging_set_level(ew32_ui8_t index, ew32_ui8_t minLevel, ew32_ui8_t maxLevel);

/**
 * Gibt das aktuell aktive minimale Log-Level zurück.
 */
ew32_i8_t ew32_logging_get_level(ew32_ui8_t index);

EW32_END_HEADER


