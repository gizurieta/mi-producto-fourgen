GLOBALS
    DEFINE g_status INTEGER
    DEFINE g_int_flag INTEGER
    DEFINE arr_detalles DYNAMIC ARRAY OF RECORD
        item_num INTEGER,
        order_num INTEGER,
        stock_num INTEGER,
        manu_code CHAR(20),
        cantidad INTEGER,
        total_price NUMERIC
    END RECORD
    DEFINE r_customer RECORD
        customer_num INTEGER,
        fname VARCHAR(50),
        lname VARCHAR(50),
        company VARCHAR(50),
        address1 VARCHAR(50),
        address2 VARCHAR(50),
        city VARCHAR(50),
        state CHAR(20),
        zipcode CHAR(20),
        phone VARCHAR(50)
    END RECORD
END GLOBALS