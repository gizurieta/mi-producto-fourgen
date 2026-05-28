DATABASE pais_legacy
GLOBALS "globals.4gl"

FUNCTION inicializar_buffers_detalle()
    CALL arr_detalles.clear()
END FUNCTION

FUNCTION refrescar_vista_vinculada(p_id)
    DEFINE p_id     INTEGER
    DEFINE r_linea RECORD
        item_num INTEGER,
        order_num INTEGER,
        stock_num INTEGER,
        manu_code CHAR(20),
        cantidad INTEGER,
        total_price NUMERIC
    END RECORD
    DECLARE cur_linked CURSOR FOR 
        SELECT item_num, order_num, stock_num, manu_code, cantidad, total_price 
        FROM items WHERE order_num = p_id
        
    CALL arr_detalles.clear()
    OPEN cur_linked
    WHILE 1
        FETCH cur_linked INTO r_linea.*
        IF status = 100 THEN 
            EXIT WHILE 
        END IF
        CALL arr_detalles.appendElement()
        LET arr_detalles[arr_detalles.getLength()].* = r_linea.*
    END WHILE
    CLOSE cur_linked
END FUNCTION

FUNCTION capturar_detalles_interactivo()
    DEFINE l_row INTEGER
    INPUT ARRAY arr_detalles WITHOUT DEFAULTS FROM s_detalles.*
        BEFORE INSERT
            LET l_row = arr_detalles.getCurrentRow()
            LET arr_detalles[l_row].item_num = arr_detalles.getLength() + 1
            LET arr_detalles[l_row].order_num = r_customer.customer_num
    END INPUT
    IF int_flag THEN 
        LET int_flag = 0 
        RETURN 0 
    END IF
    RETURN 1
END FUNCTION

FUNCTION procesar_guardado_transaccional()
    DEFINE i INTEGER
    DEFINE r_linea RECORD
        item_num INTEGER,
        order_num INTEGER,
        stock_num INTEGER,
        manu_code CHAR(20),
        cantidad INTEGER,
        total_price NUMERIC
    END RECORD
    BEGIN WORK
    DELETE FROM items WHERE order_num = r_customer.customer_num
    FOR i = 1 TO arr_detalles.getLength()
        LET r_linea.* = arr_detalles[i].*
        INSERT INTO items VALUES (r_linea.*)
        IF status != 0 THEN 
            ROLLBACK WORK 
            ERROR "❌ [FourGen] Fallo transaccion de detalles. Cambios revertidos." 
            RETURN 
        END IF
    END FOR
    COMMIT WORK
    ERROR "🎉 [FourGen MBD] Transaccion e inserciones dinamicas guardadas con éxito."
END FUNCTION
