[001] cat << 'EOF' > inyectar_stores7.sh
[002] #!/bin/bash
[003] export PGPASSWORD=fourgen_pwd
[004] echo "=================================================================="
[005] echo "🚀 INYECTANDO BASE DE DATOS DE DEMOSTRACIÓN 'STORES7' (FourGen)"
[006] echo "=================================================================="
[007] psql -h db_pruebas -U postgres -d pais_legacy -c "
[008] CREATE TABLE IF NOT EXISTS state (
[009]     code CHAR(2) PRIMARY KEY,
[010]     sname CHAR(15)
[011] );
[012] CREATE TABLE IF NOT EXISTS customer (
[013]     customer_num SERIAL PRIMARY KEY,
[014]     fname VARCHAR(15),
[015]     lname VARCHAR(15),
[016]     company VARCHAR(20),
[017]     address1 VARCHAR(20),
[018]     address2 VARCHAR(20),
[019]     city VARCHAR(15),
[020]     state CHAR(2) REFERENCES state(code),
[021]     zipcode CHAR(5),
[022]     phone VARCHAR(18)
[023] );
[024] CREATE TABLE IF NOT EXISTS manufact (
[025]     manu_code CHAR(3) PRIMARY KEY,
[026]     manu_name CHAR(15),
[027]     lead_time INTEGER
[028] );
[029] CREATE TABLE IF NOT EXISTS stock (
[030]     stock_num INTEGER,
[031]     manu_code CHAR(3) REFERENCES manufact(manu_code),
[032]     description CHAR(15),
[033]     unit_price DECIMAL(6,2),
[034]     unit CHAR(4),
[035]     PRIMARY KEY (stock_num, manu_code)
[036] );
[037] CREATE TABLE IF NOT EXISTS orders (
[038]     order_num SERIAL PRIMARY KEY,
[039]     order_date DATE DEFAULT CURRENT_DATE,
[040]     customer_num INTEGER REFERENCES customer(customer_num),
[041]     ship_instruction VARCHAR(40),
[042]     backlog CHAR(1),
[043]     po_num VARCHAR(10),
[044]     ship_date DATE,
[045]     ship_weight DECIMAL(8,2),
[046]     ship_charge DECIMAL(6,2),
[047]     paid_date DATE
[048] );
[049] CREATE TABLE IF NOT EXISTS items (
[050]     item_num INTEGER,
[051]     order_num INTEGER REFERENCES orders(order_num) ON DELETE CASCADE,
[052]     stock_num INTEGER,
[053]     manu_code CHAR(3),
[054]     cantidad INTEGER,
[055]     total_price DECIMAL(8,2),
[056]     PRIMARY KEY (order_num, item_num)
[057] );
[058] "
[059] echo "[*] Estructura DDL de tablas creada de forma exitosa."
[060] psql -h db_pruebas -U postgres -d pais_legacy -c "
[061] INSERT INTO state VALUES ('CA', 'California') ON CONFLICT DO NOTHING;
[062] INSERT INTO state VALUES ('NY', 'New York') ON CONFLICT DO NOTHING;
[063] INSERT INTO state VALUES ('TX', 'Texas') ON CONFLICT DO NOTHING;
[064] INSERT INTO customer (fname, lname, company, address1, city, state, zipcode, phone) 
[065] VALUES ('Ludwig', 'van Beethoven', 'Music Masters', '123 Symphony Lane', 'Los Angeles', 'CA', '90012', '213-555-1212') ON CONFLICT DO NOTHING;
[066] INSERT INTO customer (fname, lname, company, address1, city, state, zipcode, phone) 
[067] VALUES ('Albert', 'Einstein', 'Genius Corp', '456 Relativity Way', 'Princeton', 'NY', '08540', '609-555-3141') ON CONFLICT DO NOTHING;
[068] INSERT INTO manufact VALUES ('SMT', 'Smith Tools', 3) ON CONFLICT DO NOTHING;
[069] INSERT INTO manufact VALUES ('ANZ', 'Anza Sporting', 5) ON CONFLICT DO NOTHING;
[070] INSERT INTO stock VALUES (1, 'SMT', 'Running Shoes', 95.00, 'pair') ON CONFLICT DO NOTHING;
[071] INSERT INTO stock VALUES (2, 'ANZ', 'Tennis Racket', 120.00, 'each') ON CONFLICT DO NOTHING;
[072] INSERT INTO orders (order_date, customer_num, ship_instruction, backlog, po_num) 
[073] VALUES ('2026-05-23', 1, 'Entregar por la tarde', 'N', 'PO-999A') ON CONFLICT DO NOTHING;
[074] INSERT INTO items VALUES (1, 1, 1, 'SMT', 2, 190.00) ON CONFLICT DO NOTHING;
[075] INSERT INTO items VALUES (2, 1, 2, 'ANZ', 1, 120.00) ON CONFLICT DO NOTHING;
[076] "
[077] echo "🎉 [FourGen RDS] Base de datos 'stores7' poblada e inyectada con éxito."
[078] echo "=================================================================="
[079] EOF
[080] bash inyectar_stores7.sh

