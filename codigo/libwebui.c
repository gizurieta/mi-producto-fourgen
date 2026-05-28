#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <dlfcn.h>  /* Cabecera oficial para dlopen y dlsym, elimina los warnings */

#define EXPORT __attribute__((visibility("default")))

void emit_json_event(const char *event_type, const char *payload_fmt, ...) {
    va_list args;
    char payload[2048]; // Buffer amplio y seguro
    
    va_start(args, payload_fmt);
    vsnprintf(payload, sizeof(payload), payload_fmt, args);
    va_end(args);

    printf("{\"event\": \"%s\", %s}\n", event_type, payload);
    fflush(stdout); 
}

/* 
   INTERCEPCIÓN DE BAJO NIVEL DE NCURSES
*/

EXPORT int A4GLUI_ui_init(int argc, char *argv[]) {
    emit_json_event("UI_INIT", "\"status\": \"success\", \"message\": \"Cloud Interface Interceptor Ready\"");
    return 0;
}

// Interceptamos waddnstr usando la firma estándar de la librería ncurses
EXPORT int waddnstr(void *win, const char *str, int n) {
    typedef int (*fn_waddnstr)(void *, const char *, int);
    static fn_waddnstr orig_waddnstr = NULL;

    if (!orig_waddnstr) {
        // Buscamos la función original en los símbolos ya cargados en memoria (RTLD_NEXT)
        // Esto es mucho más rápido y seguro que abrir el archivo .so manualmente
        orig_waddnstr = (fn_waddnstr)dlsym(RTLD_NEXT, "waddnstr");
    }

    // Filtrar cadenas vacías o ruidos de control antes de enviar el JSON
    if (str && strlen(str) > 1 && strcmp(str, "dbg") != 0) {
        emit_json_event("SCREEN_CAPTURE", "\"text\": \"%s\"", str);
    }

    // Ejecutar la función original de ncurses para pintar la pantalla física perfectamente
    if (orig_waddnstr) {
        return orig_waddnstr(win, str, n);
    }
    return 0;
}

/* Stubs obligatorios de control */
EXPORT int A4GLUI_init_block(void) { return 1; }
EXPORT int A4GLUI_clr_block(void) { return 1; }
EXPORT char *A4GLUI_get_ui_name(void) { return "CloudInterceptorUI"; }

