#include "ew32_base/ew32_logging.h"
#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdarg.h>

#include "ew32_base/ew32_config.h"
#include "ew32_base/ew32_error.h"
#include <ew32_base/osa/ew32_osa_spinlock.h>
#include <ew32_base/osa/ew32_osa_api.h>

#if EW32_LOGGING_LOCKAPI == EW32_LOGGING_LOCKAPI_ATOMIC
#define EW32_LOGGING_TOKEN 6746573
#endif

#define LOGGING(I) ___ew32_logging_handle__784__[I]
#define LOGINDEX   ___ew32_logging_index__367__

struct logging_handler_struct {
    logging_handler handle;
    ew32_ui8_t minLevel;
    ew32_ui8_t maxLevel;
    #if EW32_LOGGING_LOCKAPI == EW32_LOGGING_LOCKAPI_ATOMIC
    ew32_spinlock_t lock;
    ew32_i32_t timeout;
    #elif EW32_LOGGING_LOCKAPI == EW32_LOGGING_LOCKAPI_MUTEX
    ew32_semaphore_t lock;
    ew32_i32_t timeout;
    #endif
    
};
struct logging_handler_struct LOGGING(EW32_LOGGING_NUMOFHANDLER) = {NULL};
ew32_ui8_t LOGINDEX = 0;


ew32_i8_t ew32_logging_init_ex(logging_handler handle, ew32_ui8_t minLevel, ew32_ui8_t maxLevel, ew32_i32_t timeout) {
    
    if(LOGINDEX >= EW32_LOGGING_NUMOFHANDLER) return -1;

    LOGGING(LOGINDEX).handle = handle;
    LOGGING(LOGINDEX).minLevel = minLevel;
    LOGGING(LOGINDEX).maxLevel = maxLevel;
    #if EW32_LOGGING_LOCKAPI == EW32_LOGGING_LOCKAPI_ATOMIC
        ew32_osa_spinlock_init( &LOGGING(LOGINDEX).lock );
        LOGGING(LOGINDEX).timeout = timeout;
    #elif EW32_LOGGING_LOCKAPI == EW32_LOGGING_LOCKAPI_MUTEX
        LOGGING(LOGINDEX).lock = ew32_osa_smph_binary_create();
        LOGGING(LOGINDEX).timeout = timeout;
    #endif

    


    ew32_i8_t _ret = (ew32_i8_t)LOGINDEX;
    LOGINDEX++;

    return _ret;
}
ew32_i8_t ew32_logging_send(ew32_ui8_t level, const char* tag, const char* text, ...) {
    if( EW32_LOGGING_MIN_LEVEL > level) return -EW32_DEVICE_ERROR_INVALID_ARG;


    char loc_buf[64];
    char * temp = loc_buf;
    va_list arg;
    va_list copy;
    va_start(arg, text);
    va_copy(copy, arg);
    int len = vsnprintf(temp, sizeof(loc_buf), text, copy);
    va_end(copy);
    if(len < 0) {
        va_end(arg);
        return 2;
    }
    if(len >= (int)sizeof(loc_buf)){ 
        temp = (char*) malloc(len+1);
        if(temp == NULL) {
            va_end(arg);
            return 2;
        }
        len = vsnprintf(temp, len+1, text, arg);
    }
    va_end(arg);

    
    for(int i=0; i < LOGINDEX; i++) {
  
    #if EW32_LOGGING_LOCKAPI == EW32_LOGGING_LOCKAPI_ATOMIC
        if(ew32_osa_token_spinlock_lock(&LOGGING(i).lock, EW32_LOGGING_TOKEN, LOGGING(i).timeout ) != EW32_ERROR_OK) 
            continue;
    #elif EW32_LOGGING_LOCKAPI == EW32_LOGGING_LOCKAPI_MUTEX
        if(ew32_osa_smph_lock_ex(LOGGING(i).lock, LOGGING(i).timeout, EW32_NO) != EW32_ERROR_OK) 
            continue;
    #endif
        if(level >= LOGGING(i).minLevel && level <= LOGGING(i).maxLevel) {
            if(LOGGING(i).handle != NULL) {
                LOGGING(i).handle(level, tag, temp);
            }
        }

    #if EW32_LOGGING_LOCKAPI == EW32_LOGGING_LOCKAPI_ATOMIC
        ew32_osa_token_spinlock_unlock(&LOGGING(i).lock, EW32_LOGGING_TOKEN );
    #elif EW32_LOGGING_LOCKAPI == EW32_LOGGING_LOCKAPI_MUTEX
        ew32_osa_smph_unlock_ex(LOGGING(i).lock, EW32_NO);
    #endif
        
    }
    
    
    
    if(temp != loc_buf) {
        free(temp);
    }

    return 0;
}

void ew32_logging_set_level(ew32_ui8_t index, ew32_ui8_t minLevel, ew32_ui8_t maxLevel) {
    if(index < EW32_LOGGING_NUMOFHANDLER) {
        LOGGING(index).minLevel =  (EW32_LOGGING_MIN_LEVEL <= minLevel) ? EW32_LOGGING_MIN_LEVEL : minLevel;
        LOGGING(index).maxLevel = maxLevel;
    }
}

ew32_i8_t ew32_logging_get_level(ew32_ui8_t index) {
    if(index < EW32_LOGGING_NUMOFHANDLER) {
        return LOGGING(index).minLevel;
    }
    return -1;
}

