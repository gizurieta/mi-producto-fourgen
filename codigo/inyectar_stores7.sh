#!/bin/bash
export PGPASSWORD=fourgen_pwd
echo "=================================================================="
echo "🚀 INYECTANDO BASE DE DATOS DE DEMOSTRACIÓN 'STORES7' (FourGen)"
echo "=================================================================="
psql -h db_pruebas -U postgres -d pais_legacy -c "
CREATE TABLE IF NOT EXISTS state (
    code CHAR(2) PRIMARY KEY,
    sname CHAR(15)
);
CREATE TABLE IF NOT EXISTS customer (
    customer_num SERIAL PRIMARY KEY,
    fname VARCHAR(15),
    lname VARCHAR(15),
    company VARCHAR(20),
    address1 VARCHAR(20),
    address2 VARCHAR(20),
    city VARCHAR(15),
    state CHAR(2) REFERENCES state(code),
    zipcode CHAR(5),
    phone VARCHAR(18)
);
CREATE TABLE IF NOT EXISTS manufact (
    manu_code CHAR(3) PRIMARY KEY,
    manu_name CHAR(15),
    lead_time INTEGER
);
CREATE TABLE IF NOT EXISTS stock (
    stock_num INTEGER,
    manu_code CHAR(3) REFERENCES manufact(manu_code),
    description CHAR(15),
    unit_price DECIMAL(6,2),
    unit CHAR(4),
    PRIMARY KEY (stock_num, manu_code)
);
CREATE TABLE IF NOT EXISTS orders (
    order_num SERIAL PRIMARY KEY,
    order_date DATE DEFAULT CURRENT_DATE,
    customer_num INTEGER REFERENCES customer(customer_num),
    ship_instruction VARCHAR(40),
    backlog CHAR(1),
    po_num VARCHAR(10),
    ship_date DATE,
    ship_weight DECIMAL(8,2),
    ship_charge DECIMAL(6,2),
    paid_date DATE
);
CREATE TABLE IF NOT EXISTS items (
    item_num INTEGER,
    order_num INTEGER REFERENCES orders(order_num) ON DELETE CASCADE,
    stock_num INTEGER,
    manu_code CHAR(3),
    cantidad INTEGER,
    total_price DECIMAL(8,2),
    PRIMARY KEY (order_num, item_num)
);
 "
echo "[*] Estructura DDL de tablas creada de forma exitosa."
psql -h db_pruebas -U postgres -d pais_legacy -c "
INSERT INTO state VALUES ('CA', 'California') ON CONFLICT DO NOTHING;
INSERT INTO state VALUES ('NY', 'New York') ON CONFLICT DO NOTHING;
INSERT INTO state VALUES ('TX', 'Texas') ON CONFLICT DO NOTHING;
INSERT INTO customer (fname, lname, company, address1, city, state, zipcode, phone) 
VALUES ('Ludwig', 'van Beethoven', 'Music Masters', '123 Symphony Lane', 'Los Angeles', 'CA', '90012', '213-555-1212') ON CONFLICT DO NOTHING;
INSERT INTO customer (fname, lname, company, address1, city, state, zipcode, phone) 
VALUES ('Albert', 'Einstein', 'Genius Corp', '456 Relativity Way', 'Princeton', 'NY', '08540', '609-555-3141') ON CONFLICT DO NOTHING;
INSERT INTO manufact VALUES ('SMT', 'Smith Tools', 3) ON CONFLICT DO NOTHING;
INSERT INTO manufact VALUES ('ANZ', 'Anza Sporting', 5) ON CONFLICT DO NOTHING;
INSERT INTO stock VALUES (1, 'SMT', 'Running Shoes', 95.00, 'pair') ON CONFLICT DO NOTHING;
INSERT INTO stock VALUES (2, 'ANZ', 'Tennis Racket', 120.00, 'each') ON CONFLICT DO NOTHING;
INSERT INTO orders (order_date, customer_num, ship_instruction, backlog, po_num) 
VALUES ('2026-05-23', 1, 'Entregar por la tarde', 'N', 'PO-999A') ON CONFLICT DO NOTHING;
INSERT INTO items VALUES (1, 1, 1, 'SMT', 2, 190.00) ON CONFLICT DO NOTHING;
INSERT INTO items VALUES (2, 1, 2, 'ANZ', 1, 120.00) ON CONFLICT DO NOTHING;
"
echo "🎉 [FourGen RDS] Base de datos 'stores7' poblada e inyectada con éxito."
echo "=================================================================="
