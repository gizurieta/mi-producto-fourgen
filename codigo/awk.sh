# 1. Eliminar versiones anteriores
rm -f generador_4gl.py

# 2. Inyectar la primera sección del motor RAD
cat << 'EOF' > generador_4gl.py
import json
import sys
import subprocess
import os

def ejecutar_query_sql(query):
    cmd = ["psql", "-h", "db_pruebas", "-U", "postgres", "-d", "pais_legacy", "-t", "-A", "-c", query]
    res = subprocess.run(cmd, capture_output=True, text=True, env={"PGPASSWORD": "fourgen_pwd"})
    if res.returncode != 0: return []
    return [linea.strip() for linea in res.stdout.strip().split("\n") if linea.strip()]

def fg_form(output_json_path):
    print("==================================================================")
    print("🎨 [fg.form] SCREEN FORM PAINTER - FOURGEN CASE TOOLS")
    print("==================================================================")
    query_tablas = "SELECT table_name FROM information_schema.tables WHERE table_schema='public';"
    tablas = ejecutar_query_sql(query_tablas)
    if not tablas:
        print("❌ ERROR: Base de datos stores7 vacia o inaccesible.")
        return
    print("\n--- TABLAS DISPONIBLES EN EL DICCIONARIO (STORES7) ---")
    for idx, t in enumerate(tablas): print(f"  [{idx}] {t}")
    try:
        idx_tabla = int(input("\nSeleccione el indice de la TABLA MAESTRO a pintar: "))
        tabla_seleccionada = tablas[idx_tabla]
    except: return
    query_col = f"SELECT column_name, data_type FROM information_schema.columns WHERE table_name='{tabla_seleccionada}';"
    lineas_columnas = ejecutar_query_sql(query_col)
    campos_seleccionados = []
    print(f"\n--- PINTANDO CAMPOS PARA LA TABLA: {tabla_seleccionada.upper()} ---")
    for col_raw in lineas_columnas:
        col_name, col_type = col_raw.split("|", 1) if "|" in col_raw else col_raw.split(",", 1)
        opcion = input(f"   ¿Incluir campo visual [{col_name}] ({col_type})? (S/N): ").upper()
        if opcion == "S":
            es_pk = "PRIMARY" if "num" in col_name or "SERIAL" in col_type.upper() else ""
            campo_meta = {"nombre": col_name, "tipo": col_type.replace("character varying", "varchar").upper()}
            if es_pk: campo_meta["llave"] = "PRIMARY"
            opcion_lk = input(f"      ¿Vincular ayuda visual Zoom/Lookup (F5) para {col_name}? (S/N): ").upper()
            if opcion_lk == "S":
                campo_meta["lookup"] = {"tabla": "state", "pk": "code"}
            campos_seleccionados.append(campo_meta)
    metadatos_finales = {"modulo": tabla_seleccionada.replace("_t",""), "tabla": tabla_seleccionada, "campos": campos_seleccionados}
    with open(output_json_path, "w") as f_out: json.dump(metadatos_finales, f_out, indent=2)
    print(f"💎 [fg.form] Diseno MBD guardado en: {output_json_path}")
EOF
cat << 'EOF' >> generador_4gl.py

def fg_screen(json_path):
    with open(json_path, "r") as f: data = json.load(f)
    modulo, campos = data["modulo"], data["campos"]
    per = ["DATABASE formonly", "SCREEN", "{", "==================================================", f"  MANTENIMIENTO DE {modulo.upper()} (Fourgen-AI)", "==================================================\n"]
    for i, c in enumerate(campos):
        nom = c["nombre"].replace("_", " ").title()
        largo = min(int("".join(filter(str.isdigit, c["tipo"].upper()))) if any(str.isdigit(x) for x in c["tipo"]) else 12, 20)
        hint = " (F5)" if "lookup" in c else ""
        espacio_caja = " " * largo
        per.append(f"  {nom:<18}: [f{i:03d}{espacio_caja}]{hint}")
    per.extend(["\n==================================================", "}", "\nATTRIBUTES"])
    for i, c in enumerate(campos):
        t4 = "INTEGER" if any(x in c["tipo"].upper() for x in ["SERIAL", "INT", "INTEGER"]) else "DATE" if "DATE" in c["tipo"].upper() else c["tipo"].upper()
        attr = f"f{i:03d} = formonly.{c['nombre']} TYPE {t4}"
        if c.get("llave") == "PRIMARY" or "SERIAL" in c["tipo"].upper(): attr += ", NOENTRY"
        if "CHAR" in c["tipo"].upper() or "VARCHAR" in c["tipo"].upper(): attr += ", UPSHIFT"
        per.append(attr + ";")
    per.extend(["\nINSTRUCTIONS", "DELIMITERS \"[]\""])
    with open(f"{modulo}.per", "w") as f_per: f_per.write("\n".join(per))
    print(f"⚙️ [fg.screen] Layout de pantalla generado: {modulo}.per")

def fg_code(json_path):
    with open(json_path, "r") as f: data = json.load(f)
    modulo, tabla, campos = data["modulo"], data["tabla"], data["campos"]
    pk_campo = next((c["nombre"] for c in campos if c.get("llave") == "PRIMARY"), campos["nombre"])
    lista_campos = ", ".join([c["nombre"] for c in campos])

    glo = ["GLOBALS", "    DEFINE g_status INTEGER,", "    DEFINE g_int_flag INTEGER,", f"    DEFINE r_{tabla} RECORD"]
    for c in campos:
        t4 = "INTEGER" if any(x in c["tipo"].upper() for x in ["SERIAL", "INT", "INTEGER"]) else "DATE" if "DATE" in c["tipo"].upper() else c["tipo"].upper()
        glo.append(f"        {c['nombre']} {t4},")
    glo[-1] = glo[-1].rstrip(",")
    glo.extend(["    END RECORD", "END GLOBALS"])
    
    with open("globals.4gl", "w") as f_g: f_g.write("\n".join(glo))

    m = ["DATABASE pais_legacy\n"] + glo + ["", "MAIN", "    DEFER INTERRUPT", "    OPTIONS KEYS INTERRUPT ON", f"    CALL menu_{modulo}()", "END MAIN\n", f"FUNCTION menu_{modulo}()", f"    MENU \" MANTENIMIENTO DE {modulo.upper()} \"", "        COMMAND \"Agregar\" \"Insertar nuevo registro\"", f"            CALL insertar_{modulo}()", "        COMMAND \"Consultar\" \"Buscar Maestro y refrescar Vistas Vinculadas\"", f"            CALL consultar_{modulo}()", "        COMMAND \"Salir\" \"Regresar\"", "            EXIT MENU", "    END MENU", "END FUNCTION"]
    with open("main.4gl", "w") as f_m: f_m.write("\n".join(m))

    h = ["DATABASE pais_legacy\n"] + glo + ["", f"FUNCTION insertar_{modulo}()", f"    OPEN FORM f_{modulo} FROM \"{modulo}\"", f"    DISPLAY FORM f_{modulo}\"", "    CALL inicializar_buffers_detalle()", f"    INPUT r_{tabla}.* WITHOUT DEFAULTS FROM {lista_campos}"]
    for c in campos:
        if "lookup" in c:
            h.extend(["        ON KEY (F5, CONTROL-B)", f"            IF INFIELD({c['nombre']}) THEN", f"                CALL ejecutar_zoom_{c['lookup']['tabla']}() RETURNING r_{tabla}.{c['nombre']}", f"                DISPLAY r_{tabla}.{c['nombre']} TO formonly.{c['nombre']}", "            END IF"])
    h.extend(["    END INPUT", "    IF int_flag THEN", "        LET int_flag = 0", f"        CLOSE FORM f_{modulo}", "        RETURN", "    END IF", "    IF capturar_detalles_interactivo() THEN", "        CALL procesar_guardado_transaccional()", "    END IF", f"    CLOSE FORM f_{modulo}", "END FUNCTION"])
    with open("header.4gl", "w") as f_h: f_h.write("\n".join(h))

    d = ["DATABASE pais_legacy\n"] + glo + ["", "DEFINE t_linea RECORD", "    item_num INTEGER,", "    order_num INTEGER,", "    stock_num INTEGER,", "    manu_code CHAR(3),", "    cantidad INTEGER,", "    total_price DECIMAL(8,2)", "END RECORD", "DEFINE arr_detalles DYNAMIC ARRAY OF RECORD LIKE t_linea", "FUNCTION inicializar_buffers_detalle()", "    CALL arr_detalles.clear()", "END FUNCTION\n", f"FUNCTION refrescar_vista_vinculada(p_id)", "    DEFINE l_id INTEGER", "    DEFINE r_linea RECORD LIKE t_linea", "    LET l_id = p_id", "    CALL arr_detalles.clear()", "    DECLARE cur_linked CURSOR FOR SELECT item_num, order_num, stock_num, manu_code, cantidad, total_price FROM items WHERE order_num = l_id ORDER BY item_num", "    OPEN cur_linked", "    WHILE 1", "        FETCH cur_linked INTO r_linea.*", "        IF status = 100 THEN EXIT WHILE END IF", "        CALL arr_detalles.appendElement()", "        LET arr_detalles[arr_detalles.getLength()].* = r_linea.*", "    END WHILE", "    CLOSE cur_linked", "END FUNCTION\n", f"FUNCTION capturar_detalles_interactivo()", "    INPUT ARRAY arr_detalles WITHOUT DEFAULTS FROM s_detalles.*", "        BEFORE INSERT", "            DEFINE l_row INTEGER", "            LET l_row = arr_detalles.getCurrentRow()", "            LET arr_detalles[l_row].item_num = arr_detalles.getLength() + 1", f"            LET arr_detalles[l_row].order_num = r_{tabla}.{pk_campo}", "    END INPUT ARRAY", "    IF int_flag THEN LET int_flag = 0 RETURN 0 END IF", "    RETURN 1", "END FUNCTION\n", "FUNCTION procesar_guardado_transaccional()", "    DEFINE i INTEGER", "    DEFINE r_linea RECORD LIKE t_linea", "    BEGIN WORK", f"    DELETE FROM items WHERE order_num = r_{tabla}.{pk_campo}", "    FOR i = 1 TO arr_detalles.getLength()", "        LET r_linea.* = arr_detalles[i].*", "        INSERT INTO items VALUES (r_linea.*)", "        IF status != 0 THEN ROLLBACK WORK ERROR \"Fallo transaccion de detalles.\" RETURN END IF", "    END FOR", "    COMMIT WORK", "    ERROR \"[FourGen MBD] Bache transaccional guardado con exito en el servidor.\"", "END FUNCTION"]
    with open("detail.4gl", "w") as f_d: f_d.write("\n".join(d))
EOF
cat << 'EOF' >> generador_4gl.py

    mid = ["DATABASE pais_legacy\n"] + glo + ["", f"FUNCTION consultar_{modulo}()", "    DEFINE l_id INTEGER", f"    OPEN FORM f_{modulo} FROM \"{modulo}\"", f"    DISPLAY FORM f_{modulo}\"", "    PROMPT \"Ingrese la PK del Maestro a consultar: \" FOR l_id", f"    SELECT * INTO r_{tabla}.* FROM {tabla} WHERE {pk_campo} = l_id", "    IF status = 0 THEN", f"        CALL refrescar_vista_vinculada(l_id)"]
    for c in campos: mid.append(f"        DISPLAY r_{tabla}.{c['nombre']} TO formonly.{c['nombre']}")
    mid.extend(["        ERROR \"Maestro localizado y Vista Vinculada sincronizada. Presione una tecla.\"", "    ELSE", "        ERROR \"ERROR: Registro maestro no encontrado.\"", "    END IF", f"    CLOSE FORM f_{modulo}", "END FUNCTION"]) 
    for c in campos:
        if "lookup" in c:
            lk = c["lookup"]
            mid.extend([f"FUNCTION ejecutar_zoom_{lk['tabla']}()", "    DEFINE l_id CHAR(2)", "    DEFINE l_desc CHAR(15)", "    DEFINE l_sel INTEGER", "    LET l_sel = 0", "    OPEN WINDOW w_zoom AT 6, 12 WITH 10 ROWS, 50 COLUMNS ATTRIBUTE(BORDER)", "    OPEN FORM f_zoom FROM \"look_state\"", "    DISPLAY FORM f_zoom", "    DECLARE cur_zoom CURSOR FOR SELECT code, sname FROM state", "    OPEN cur_zoom", "    MENU \" ZOOM SELECCION DE ESTADO \"", "        COMMAND \"Siguiente\" \"Ver prox. registro\"", "            FETCH cur_zoom INTO l_id, l_desc", "            IF status = 100 THEN CLOSE cur_zoom OPEN cur_zoom FETCH cur_zoom INTO l_id, l_desc END IF", "            DISPLAY l_id TO formonly.code", "            DISPLAY l_desc TO formonly.sname", "        COMMAND \"Seleccionar\" \"Confirmar dato\"", "            LET l_sel = 1 EXIT MENU", "        COMMAND \"Cancelar\" \"Salir\"", "            LET l_id = \"  \" EXIT MENU", "    END MENU", "    CLOSE cur_zoom CLOSE FORM f_zoom CLOSE WINDOW w_zoom", "    IF l_sel = 1 THEN RETURN l_id ELSE RETURN \"  \" END IF", "END FUNCTION"])
    with open("midlevel.4gl", "w") as f_mid: f_mid.write("\n".join(mid))
    print("💎 [fg.code] Suite modular MBD con Inyeccion de Globals Directa exportada.")

def fg_compile(json_path):
    with open(json_path, "r") as f_in: data = json.load(f_in)
    modulo = data["modulo"]
    print("==================================================================")
    print(f"⚡ [fg.compile] COMPILACIÓN EN CADENA: PROCESANDO {modulo.upper()}")
    print("==================================================================")
    subprocess.run(["4glpc", f"{modulo}.per"])
    if os.path.exists("look_state.per"):
        subprocess.run(["4glpc", "look_state.per"])
    lista_fuentes = ["main.4gl", "header.4gl", "detail.4gl", "midlevel.4gl"]
    res_link = subprocess.run(["4glpc"] + lista_fuentes + ["-o", f"{modulo}.exe"], capture_output=True, text=True)
    if res_link.returncode == 0:
        print(f"🎉 ¡ÉXITO! Ejecutable Binario Generado: ./{modulo}.exe")
    else:
        print("❌ ERROR en el Linker:", res_link.stderr)

if __name__ == "__main__":
    if len(sys.argv) < 3:
        print("Uso: python3 generador_4gl.py [fg.form | fg.screen | fg.code | fg.compile] [archivo.json]")
        sys.exit(1)
    cmd = sys.argv[1]
    path = sys.argv[2]
    if cmd == "fg.form": fg_form(path)
    elif cmd == "fg.screen": fg_screen(path)
    elif cmd == "fg.code": fg_code(path)
    elif cmd == "fg.compile": fg_compile(path)
EOF

