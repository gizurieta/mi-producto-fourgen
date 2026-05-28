DATABASE pais_legacy
GLOBALS "globals.4gl"

FUNCTION insertar_customer()
    OPEN FORM f_customer FROM "customer"
    DISPLAY FORM f_customer
    CALL inicializar_buffers_detalle()
    
    INPUT r_customer.* WITHOUT DEFAULTS FROM customer_num, fname, lname, company, address1, address2, city, state, zipcode, phone
        ON KEY (F5, CONTROL-B)
            IF INFIELD(customer_num) THEN
                CALL ejecutar_zoom_state() RETURNING r_customer.customer_num
                DISPLAY r_customer.customer_num TO formonly.customer_num
            END IF
        ON KEY (F5, CONTROL-B)
            IF INFIELD(fname) THEN
                CALL ejecutar_zoom_state() RETURNING r_customer.fname
                DISPLAY r_customer.fname TO formonly.fname
            END IF
        ON KEY (F5, CONTROL-B)
            IF INFIELD(lname) THEN
                CALL ejecutar_zoom_state() RETURNING r_customer.lname
                DISPLAY r_customer.lname TO formonly.lname
            END IF
        ON KEY (F5, CONTROL-B)
            IF INFIELD(city) THEN
                CALL ejecutar_zoom_state() RETURNING r_customer.city
                DISPLAY r_customer.city TO formonly.city
            END IF
        ON KEY (F5, CONTROL-B)
            IF INFIELD(state) THEN
                CALL ejecutar_zoom_state() RETURNING r_customer.state
                DISPLAY r_customer.state TO formonly.state
            END IF
    END INPUT
    
    IF int_flag THEN
        LET int_flag = 0
        CLOSE FORM f_customer
        RETURN
    END IF
    
    IF capturar_detalles_interactivo() THEN
        CALL procesar_guardado_transaccional()
    END IF
    CLOSE FORM f_customer
END FUNCTION
