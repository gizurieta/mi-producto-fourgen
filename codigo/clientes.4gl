DATABASE pais_legacy

MAIN
    DEFER INTERRUPT
    CALL menu_clientes()
END MAIN

FUNCTION menu_clientes()
    MENU " MANTENIMIENTO DE CLIENTES "
        COMMAND "Agregar" "Insertar nuevo registro"
            CALL insertar_clientes()
        COMMAND "Consultar" "Buscar registro por ID"
            CALL consultar_clientes()
        COMMAND "Salir" "Regresar al menu anterior Trim"
            EXIT MENU
    END MENU
END FUNCTION

FUNCTION insertar_clientes()
    DEFINE r_clientes_t RECORD
        id_cliente INTEGER,
        nombre CHAR(50),
        telefono CHAR(15),
        id_pais INTEGER
    END RECORD
    DEFINE id_cliente INTEGER
    DEFINE nombre CHAR(50)
    DEFINE telefono CHAR(15)
    DEFINE id_pais INTEGER
    OPEN FORM f_clientes FROM "clientes"
    DISPLAY FORM f_clientes
    
    INPUT id_cliente, nombre, telefono, id_pais WITHOUT DEFAULTS FROM id_cliente, nombre, telefono, id_pais
        ON KEY (F5, CONTROL-B)
            IF INFIELD(id_pais) THEN
                CALL lookup_paises_t() RETURNING id_pais
                DISPLAY id_pais TO formonly.id_pais
            END IF
    END INPUT
    
    IF int_flag THEN
        LET int_flag = 0
        CLOSE FORM f_clientes
        RETURN
    END IF
    LET r_clientes_t.id_cliente = id_cliente
    LET r_clientes_t.nombre = nombre
    LET r_clientes_t.telefono = telefono
    LET r_clientes_t.id_pais = id_pais
    INSERT INTO clientes_t VALUES (r_clientes_t.*)
    IF status = 0 THEN
        ERROR "Registro guardado exitosamente. Presione una tecla."
    ELSE
        ERROR "ERROR SQL al guardar: ", status, ". Presione una tecla."
    END IF
    CLOSE FORM f_clientes
END FUNCTION

FUNCTION consultar_clientes()
    DEFINE l_id INTEGER
    DEFINE r_clientes_t RECORD
        id_cliente INTEGER,
        nombre CHAR(50),
        telefono CHAR(15),
        id_pais INTEGER
    END RECORD
    OPEN FORM f_clientes FROM "clientes"
    DISPLAY FORM f_clientes
    
    PROMPT "Ingrese el ID a buscar: " FOR l_id
    
    SELECT * INTO r_clientes_t.* FROM clientes_t WHERE id_cliente = l_id
    IF status = 0 THEN
        DISPLAY r_clientes_t.id_cliente TO formonly.id_cliente
        DISPLAY r_clientes_t.nombre TO formonly.nombre
        DISPLAY r_clientes_t.telefono TO formonly.telefono
        DISPLAY r_clientes_t.id_pais TO formonly.id_pais
        ERROR "Registro localizado. Presione una tecla."
    ELSE
        ERROR "ERROR: Registro no encontrado. Presione una tecla."
    END IF
    CLOSE FORM f_clientes
END FUNCTION

FUNCTION lookup_paises_t()
    DEFINE l_id INTEGER
    DEFINE l_desc CHAR(50)
    DEFINE l_seleccionado INTEGER
    LET l_seleccionado = 0
    OPEN WINDOW w_look AT 5, 10 WITH 10 ROWS, 50 COLUMNS ATTRIBUTE(BORDER)
    OPEN FORM f_look FROM "look_paises_t"
    DISPLAY FORM f_look
    DISPLAY " VENTANA DE AYUDA: SELECCION " TO formonly.title
    DISPLAY " Use las opciones para buscar " TO formonly.msg
    DECLARE cur_look CURSOR FOR SELECT id_pais, nombre_pais FROM paises_t
    OPEN cur_look
    MENU " COMPATIBILIDAD ZOOM (FOURGEN) "
        COMMAND "Siguiente" "Ver el proximo registro disponible"
            FETCH cur_look INTO l_id, l_desc
            IF status = 100 THEN
                ERROR "Fin de los registros. Reabriendo lista..."
                CLOSE cur_look
                OPEN cur_look
                FETCH cur_look INTO l_id, l_desc
            END IF
            DISPLAY l_id TO formonly.id_pais
            DISPLAY l_desc TO formonly.descripcion
        COMMAND "Seleccionar" "Llevar este codigo al formulario principal"
            LET l_seleccionado = 1
            EXIT MENU
        COMMAND "Cancelar" "Salir sin elegir nada"
            LET l_id = 0
            EXIT MENU
    END MENU
    CLOSE cur_look
    CLOSE FORM f_look
    CLOSE WINDOW w_look
    IF l_seleccionado = 1 THEN
        RETURN l_id
    ELSE
        RETURN 0
    END IF
END FUNCTION