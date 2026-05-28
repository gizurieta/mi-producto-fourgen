DATABASE pais_legacy
GLOBALS "globals.4gl"

MAIN
    DEFER INTERRUPT
    CALL menu_customer()
END MAIN

FUNCTION menu_customer()
    MENU " MANTENIMIENTO DE CUSTOMER "
        COMMAND "Agregar" "Insertar nuevo registro"
            CALL insertar_customer()
        COMMAND "Consultar" "Buscar Maestro y Vistas Vinculadas"
            CALL consultar_customer()
        COMMAND "Salir" "Regresar al menu anterior"
            EXIT MENU
    END MENU
END FUNCTION
