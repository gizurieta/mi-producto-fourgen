DATABASE pais_legacy
GLOBALS "globals.4gl"

FUNCTION consultar_customer()
    DEFINE l_id INTEGER
    OPEN FORM f_customer FROM "customer"
    DISPLAY FORM f_customer
    PROMPT "Ingrese la PK del Maestro a consultar: " FOR l_id
    
    SELECT * INTO r_customer.* FROM customer WHERE customer_num = l_id
    IF status = 0 THEN
        CALL refrescar_vista_vinculada(l_id)
        DISPLAY r_customer.customer_num TO formonly.customer_num
        DISPLAY r_customer.fname TO formonly.fname
        DISPLAY r_customer.lname TO formonly.lname
        DISPLAY r_customer.company TO formonly.company
        DISPLAY r_customer.address1 TO formonly.address1
        DISPLAY r_customer.address2 TO formonly.address2
        DISPLAY r_customer.city TO formonly.city
        DISPLAY r_customer.state TO formonly.state
        DISPLAY r_customer.zipcode TO formonly.zipcode
        DISPLAY r_customer.phone TO formonly.phone
        DISPLAY ARRAY arr_detalles TO s_detalles.*
        ERROR "[FourGen] Maestro localizado y Vista Vinculada sincronizada. Presione una tecla."
    ELSE
        ERROR "❌ ERROR: Registro maestro no encontrado."
    END IF
    CLOSE FORM f_customer
END FUNCTION

FUNCTION ejecutar_zoom_state()
    DEFINE l_id CHAR(2)
    DEFINE l_desc CHAR(15)
    DEFINE l_sel INTEGER
    LET l_sel = 0
    OPEN WINDOW w_zoom AT 6, 12 WITH 10 ROWS, 50 COLUMNS ATTRIBUTE(BORDER)
    OPEN FORM f_zoom FROM "look_state"
    DISPLAY FORM f_zoom
    DECLARE cur_zoom_state CURSOR FOR SELECT code, sname FROM state
    OPEN cur_zoom_state
    MENU " ZOOM SELECCION DE ESTADO "
        COMMAND "Siguiente" "Ver prox. registro"
            FETCH cur_zoom_state INTO l_id, l_desc
            IF status = 100 THEN 
                CLOSE cur_zoom_state 
                OPEN cur_zoom_state 
                FETCH cur_zoom_state INTO l_id, l_desc 
            END IF
            DISPLAY l_id TO formonly.code
            DISPLAY l_desc TO formonly.sname
        COMMAND "Seleccionar" "Confirmar dato"
            LET l_sel = 1 
            EXIT MENU
        COMMAND "Cancelar" "Salir"
            LET l_id = "  " 
            EXIT MENU
    END MENU
    CLOSE cur_zoom_state 
    CLOSE FORM f_zoom 
    CLOSE WINDOW w_zoom
    IF l_sel = 1 THEN RETURN l_id ELSE RETURN "  " END IF
END FUNCTION

