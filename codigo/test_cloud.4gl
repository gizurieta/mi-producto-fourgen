MAIN
    # Eliminamos el OPTIONS que causaba el error de sintaxis
    
    # 1. Probamos la intercepción de ventanas (Sintaxis estándar Informix)
    OPEN WINDOW w_modulo AT 5, 10 WITH 10 ROWS, 50 COLUMNS 
        ATTRIBUTE(BORDER)

    # 2. Probamos la intercepción de despliegue de datos
    DISPLAY "Conectado Exitosamente a PostgreSQL via Aubit" AT 3, 2
    DISPLAY "Procesando Lote de Datos..." AT 5, 2

    # 3. Probamos la intercepción de un menú estructurado
    MENU "Menu Principal"
        COMMAND "Clientes" "Administracion de Clientes"
            DISPLAY "Cargando modulo clientes..." AT 7, 2
        COMMAND "Salir" "Cerrar Aplicacion"
            EXIT MENU
    END MENU

    CLOSE WINDOW w_modulo
END MAIN

