import json
import sys
import subprocess
import os
import http.server
import socketserver

def ejecutar_query_sql(query):
    cmd = ["psql", "-h", "db_pruebas", "-U", "postgres", "-d", "pais_legacy", "-t", "-A", "-c", query]
    res = subprocess.run(cmd, capture_output=True, text=True, env={"PGPASSWORD": "fourgen_pwd"})
    if res.returncode != 0: return []
    return [linea.strip() for linea in res.stdout.strip().split("\n") if linea.strip()]

HTML_PAINTER = """<!DOCTYPE html>
<html lang="es">
<head>
    <meta charset="UTF-8">
    <title>FourGen AI - Screen Form Painter Wizard</title>
    <style>
        body { font-family: -apple-system, BlinkMacSystemFont, "Segoe UI", Roboto, sans-serif; background: #f1f5f9; color: #1e293b; margin: 0; padding: 20px; }
        .header { background: #1e293b; color: white; padding: 15px 20px; border-radius: 8px; margin-bottom: 20px; display: flex; justify-content: space-between; align-items: center; }
        .designer-container { display: grid; grid-template-columns: 1fr 1fr 1fr; gap: 20px; min-height: 500px; }
        .panel { background: white; border-radius: 8px; box-shadow: 0 1px 3px rgba(0,0,0,0.1); padding: 15px; border: 2px dashed #cbd5e1; display: flex; flex-direction: column; }
        .panel-title { font-weight: bold; margin-bottom: 15px; color: #0f172a; padding-bottom: 5px; border-bottom: 2px solid #e2e8f0; display: flex; justify-content: space-between; }
        .drop-zone { flex-grow: 1; min-height: 400px; background: #f8fafc; border-radius: 6px; padding: 10px; }
        .field-card { background: white; border: 1px solid #e2e8f0; padding: 10px; margin-bottom: 8px; border-radius: 6px; cursor: grab; display: flex; justify-content: space-between; align-items: center; box-shadow: 0 1px 2px rgba(0,0,0,0.05); }
        .btn-submit { background: #ff4b4b; color: white; border: none; padding: 10px 20px; font-weight: bold; border-radius: 6px; cursor: pointer; font-size: 14px; }
        .badge { font-size: 11px; padding: 2px 6px; border-radius: 4px; background: #e2e8f0; }
        .badge.pk { background: #fee2e2; color: #991b1b; font-weight: bold; }
        .input-fk { width: 90%; padding: 8px; margin-top: 15px; border-radius: 4px; border: 1px solid #cbd5e1; }
    </style>
</head>
<body>
    <div class="header">
        <h2>🎨 FourGen RDS - Screen Form Painter Interactive Wizard</h2>
        <button class="btn-submit" onclick="guardarDisenoMBD()">⚡ Consolidar Meta-Esquema MBD</button>
    </div>
    <div class="designer-container">
        <div class="panel" style="border-style: solid;">
            <div class="panel-title">📋 Diccionario de Campos <span class="badge">Disponibles</span></div>
            <div id="caja-origen" class="drop-zone" ondragover="allowDrop(event)" ondrop="drop(event, 'origen')">__CAMPOS_DICCIONARIO__</div>
        </div>
        <div class="panel">
            <div class="panel-title">🏛️ Sección Superior (Cabecera Maestro)</div>
            <div id="caja-maestro" class="drop-zone" ondragover="allowDrop(event)" ondrop="drop(event, 'maestro')"></div>
        </div>
        <div class="panel">
            <div class="panel-title">📊 Sección Inferior (Grid de Detalles)</div>
            <div id="caja-detalle" class="drop-zone" ondragover="allowDrop(event)" ondrop="drop(event, 'detalle')"></div>
            <input type="text" id="input-fk" class="input-fk" placeholder="Escriba el nombre del campo de relación (FK)">
        </div>
    </div>
    <script>
        function allowDrop(ev) { ev.preventDefault(); }
        function drag(ev) { ev.dataTransfer.setData("text", ev.target.id); }
        function drop(ev, destino) {
            ev.preventDefault();
            var data = ev.dataTransfer.getData("text");
            var card = document.getElementById(data);
            if (ev.target.classList.contains('drop-zone')) { ev.target.appendChild(card); }
            else { ev.target.closest('.drop-zone').appendChild(card); }
        }
        function guardarDisenoMBD() {
            let camposM = []; let camposD = [];
            document.querySelectorAll('#caja-maestro .field-card').forEach(card => {
                camposM.push({ nombre: card.dataset.nombre, tipo: card.dataset.tipo, llave: card.dataset.pk });
            });
            document.querySelectorAll('#caja-detalle .field-card').forEach(card => {
                camposD.push({ nombre: card.dataset.nombre, tipo: card.dataset.tipo });
            });
            let fk = document.getElementById('input-fk').value || "order_num";
            if(camposM.length === 0 || camposD.length === 0) { alert("⚠️ El Maestro y Detalle no pueden estar vacios."); return; }
            let payload = { modulo: "customer", tabla_maestro: "customer", campos_maestro: camposM, tabla_detalle: "items", campos_detalle: camposD, fk_relacion: fk };
            fetch('/save', { method: 'POST', headers: { 'Content-Type': 'application/json' }, body: JSON.stringify(payload) })
            .then(res => res.json()).then(data => { alert("💎 Guardado. Regresa a la terminal y presiona Ctrl+C para apagar el socket."); });
        }
    </script>
</body>
</html>"""
class SafePainterHandler(http.server.SimpleHTTPRequestHandler):
    def do_GET(self):
        if self.path == "/":
            self.send_response(200)
            self.send_header("Content-Type", "text/html; charset=utf-8")
            self.end_headers()
            query_m = "SELECT column_name, data_type FROM information_schema.columns WHERE table_name='customer';"
            query_d = "SELECT column_name, data_type FROM information_schema.columns WHERE table_name='items';"
            cols = ejecutar_query_sql(query_m) + ejecutar_query_sql(query_d)
            vistas_procesadas = set()
            cards_html = ""
            for col_raw in cols:
                col_name, col_type = col_raw.split("|", 1) if "|" in col_raw else col_raw.split(",", 1)
                if col_name in vistas_procesadas: continue
                vistas_procesadas.add(col_name)
                is_pk = "PRIMARY" if "num" in col_name or "SERIAL" in col_type.upper() else ""
                badge = f'<span class="badge pk">PK</span>' if is_pk else f'<span class="badge">{col_type}</span>'
                cards_html += f"""\n                <div id="field-{col_name}" class="field-card" draggable="true" ondragstart="drag(event)" data-nombre="{col_name}" data-tipo="{col_type}" data-pk="{is_pk}">\n                    <strong>{col_name}</strong>\n                    {badge}\n                </div>\n                """
            html_renderizado = HTML_PAINTER.replace("__CAMPOS_DICCIONARIO__", cards_html)
            self.wfile.write(html_renderizado.encode('utf-8'))
        else:
            super().do_GET()

    def do_POST(self):
        if self.path == "/save":
            content_length = int(self.headers['Content-Length'])
            post_data = self.rfile.read(content_length)
            payload = json.loads(post_data.decode('utf-8'))
            with open("modulo_actual.json", "w") as f_out: json.dump(payload, f_out, indent=2)
            self.send_response(200)
            self.send_header("Content-Type", "application/json")
            self.end_headers()
            self.wfile.write(json.dumps({"status": "success"}).encode('utf-8'))

def fg_form(output_json_path):
    print("==================================================================")
    print("🚀 [FourGen RAD] SERVIDOR ACTIVO EN EL PUERTO 8080")
    print("==================================================================")
    socketserver.TCPServer.allow_reuse_address = True
    with socketserver.TCPServer(("", 8080), SafePainterHandler) as httpd:
        try:
            httpd.serve_forever()
        except KeyboardInterrupt:
            print("\n🛑 Apagando el servidor web...")

def fg_screen(json_path):
    with open(json_path, "r") as f: data = json.load(f)
    modulo, campos_m, campos_d = data["modulo"], data["campos_maestro"], data["campos_detalle"]
    per = ["DATABASE formonly", "SCREEN", "{", "==================================================", f"  MANTENIMIENTO DE {modulo.upper()} (Fourgen-AI)", "=================================================="]
    for i, c in enumerate(campos_m):
        nom = c["nombre"].replace("_", " ").title()
        largo = min(int("".join(filter(str.isdigit, c["tipo"].upper()))) if any(str.isdigit(x) for x in c["tipo"]) else 12, 20)
        espacio_caja = " " * largo
        per.append(f"  {nom:<18}: [f{i:03d}{espacio_caja}]")
    per.extend(["\n--------------------------------------------------", "                        LÍNEAS / DETALLES", "--------------------------------------------------"])
    cabecera_grid, linea_grid = "  ", "  "
    for i, c in enumerate(campos_d):
        cabecera_grid += f"{c['nombre'].replace('_',' ').title()[:12]:<14}"
        linea_grid += f"[d{i:03d}        ] "
    per.extend([cabecera_grid, linea_grid, linea_grid, "==================================================\n}", "ATTRIBUTES"])
    for i, c in enumerate(campos_m):
        t4 = "INTEGER" if any(x in c["tipo"].upper() for x in ["SERIAL", "INT", "INTEGER"]) else "DATE" if "DATE" in c["tipo"].upper() else c["tipo"].upper()
        attr = f"f{i:03d} = formonly.{c['nombre']} TYPE {t4}"
        if c.get("llave") == "PRIMARY" or "SERIAL" in c["tipo"].upper(): attr += ", NOENTRY"
        if "CHAR" in c["tipo"].upper() or "VARCHAR" in c["tipo"].upper(): attr += ", UPSHIFT"
        per.append(attr + ";")
    lista_inst_fields = []
    for i, c in enumerate(campos_d):
        t4 = "INTEGER" if any(x in c["tipo"].upper() for x in ["SERIAL", "INT", "INTEGER"]) else "DATE" if "DATE" in c["tipo"].upper() else c["tipo"].upper()
        attr = f"d{i:03d} = formonly.{c['nombre']} TYPE {t4}"
        if "CHAR" in c["tipo"].upper() or "VARCHAR" in c["tipo"].upper(): attr += ", UPSHIFT"
        per.append(attr + ";")
        lista_inst_fields.append(c["nombre"])
    per.extend(["\nINSTRUCTIONS", "DELIMITERS \"[]\"", f"SCREEN RECORD s_detalles ({', '.join(lista_inst_fields)})"])
    with open(f"{modulo}.per", "w") as f_per: f_per.write("\n".join(per))
    print(f"⚙️ [fg.screen] Layout dinámico generado: {modulo}.per")
def fg_code(json_path):
    with open(json_path, "r") as f: data = json.load(f)
    modulo, t_maestro, campos_m, t_detalle, campos_d, fk_relacion = data["modulo"], data["tabla_maestro"], data["campos_maestro"], data["tabla_detalle"], data["campos_detalle"], data["fk_relacion"]
    pk_campo = next((c["nombre"] for c in campos_m if c.get("llave") == "PRIMARY"), campos_m["nombre"])
    lista_campos_m = ", ".join([c["nombre"] for c in campos_m])
    bloque_globals = "GLOBALS\n    DEFINE g_status INTEGER\n    DEFINE g_int_flag INTEGER\n    DEFINE arr_detalles DYNAMIC ARRAY OF RECORD\n"
    for c in campos_d:
        t4 = "INTEGER" if any(x in c["tipo"].upper() for x in ["SERIAL", "INT", "INTEGER"]) else "DATE" if "DATE" in c["tipo"].upper() else "VARCHAR(50)" if "VARCHAR" in c["tipo"].upper() else "CHAR(20)"
        bloque_globals += f"        {c['nombre']} {t4},\n"
    bloque_globals = bloque_globals.rstrip(",\n") + f"\n    END RECORD\n    DEFINE r_{t_maestro} RECORD\n"
    for c in campos_m:
        t4 = "INTEGER" if any(x in c["tipo"].upper() for x in ["SERIAL", "INT", "INTEGER"]) else "DATE" if "DATE" in c["tipo"].upper() else "VARCHAR(50)" if "VARCHAR" in c["tipo"].upper() else "CHAR(20)"
        bloque_globals += f"        {c['nombre']} {t4},\n"
    bloque_globals = bloque_globals.rstrip(",\n") + f"\n    END RECORD\nEND GLOBALS"
    with open("globals.4gl", "w") as f_g: f_g.write(bloque_globals)
    with open("main.4gl", "w") as f_m: f_m.write(f'DATABASE pais_legacy\nGLOBALS "globals.4gl"\nMAIN\n    DEFER INTERRUPT\n    CALL menu_{modulo}()\nEND MAIN\nFUNCTION menu_{modulo}()\n    MENU " MANTENIMIENTO DE {modulo.upper()} "\n        COMMAND "Agregar" "Insertar nuevo" CALL insertar_{modulo}()\n        COMMAND "Consultar" "Buscar" CALL consultar_{modulo}()\n        COMMAND "Salir" "Regresar" EXIT MENU\n    END MENU\nEND FUNCTION\n')
    with open("header.4gl", "w") as f_h: f_h.write(f'DATABASE pais_legacy\nGLOBALS "globals.4gl"\nFUNCTION insertar_{modulo}()\n    OPEN FORM f_{modulo} FROM "{modulo}"\n    DISPLAY FORM f_{modulo}\n    CALL inicializar_buffers_detalle()\n    INPUT r_{t_maestro}.* WITHOUT DEFAULTS FROM {lista_campos_m}\n    END INPUT\n    IF int_flag THEN LET int_flag = 0 CLOSE FORM f_{modulo} RETURN END IF\n    IF capturar_detalles_interactivo() THEN CALL procesar_guardado_transaccional() END IF\n    CLOSE FORM f_{modulo}\nEND FUNCTION\n')
    lista_fields_d = ", ".join([c["nombre"] for c in campos_d])
    detail_src = f'DATABASE pais_legacy\nGLOBALS "globals.4gl"\nFUNCTION inicializar_buffers_detalle()\n    CALL arr_detalles.clear()\nEND FUNCTION\nFUNCTION refrescar_vista_vinculada(p_id)\n    DEFINE p_id INTEGER\n    DEFINE r_linea RECORD\n'
    for c in campos_d:
        t4 = "INTEGER" if any(x in c["tipo"].upper() for x in ["SERIAL", "INT", "INTEGER"]) else "DATE" if "DATE" in c["tipo"].upper() else "VARCHAR(50)" if "VARCHAR" in c["tipo"].upper() else "CHAR(20)"
        detail_src += f"        {c['nombre']} {t4},\n"
    detail_src = detail_src.rstrip(",\n") + f'\\n    END RECORD\n    DECLARE cur_linked CURSOR FOR SELECT {lista_fields_d} FROM {t_detalle} WHERE {fk_relacion} = p_id\n    CALL arr_detalles.clear()\n    OPEN cur_linked\n    WHILE 1\n        FETCH cur_linked INTO r_linea.*\n        IF status = 100 THEN EXIT WHILE END IF\n        CALL arr_detalles.appendElement()\n        LET arr_detalles[arr_detalles.getLength()].* = r_linea.*\n    END WHILE\n    CLOSE cur_linked\nEND FUNCTION\nFUNCTION capturar_detalles_interactivo()\n    DEFINE l_row INTEGER\n    INPUT ARRAY arr_detalles WITHOUT DEFAULTS FROM s_detalles.*\n        BEFORE INSERT\n            LET l_row = arr_detalles.getCurrentRow()\n            LET arr_detalles[l_row].item_num = arr_detalles.getLength() + 1\n            LET arr_detalles[l_row].{fk_relacion} = r_{t_maestro}.{pk_campo}\n    END INPUT\n    IF int_flag THEN LET int_flag = 0 RETURN 0 END IF\n    RETURN 1\nEND FUNCTION\nFUNCTION procesar_guardado_transaccional()\n    DEFINE i INTEGER\n    DEFINE r_linea RECORD\n'
    for c in campos_d:
        t4 = "INTEGER" if any(x in c["tipo"].upper() for x in ["SERIAL", "INT", "INTEGER"]) else "DATE" if "DATE" in c["tipo"].upper() else "VARCHAR(50)" if "VARCHAR" in c["tipo"].upper() else "CHAR(20)"
        detail_src += f"        {c['nombre']} {t4},\n"
    detail_src = detail_src.rstrip(",\n") + f'\\n    END RECORD\n    BEGIN WORK\n    DELETE FROM {t_detalle} WHERE {fk_relacion} = r_{t_maestro}.{pk_campo}\n    FOR i = 1 TO arr_detalles.getLength()\n        LET r_linea.* = arr_detalles[i].*\n        INSERT INTO {t_detalle} VALUES (r_linea.*)\n        IF status != 0 THEN ROLLBACK WORK ERROR "Fallo transaccion." RETURN END IF\n    END FOR\n    COMMIT WORK\n    ERROR "[FourGen] Bache transaccional guardado."\nEND FUNCTION\n'
    with open("detail.4gl", "w") as f_d: f_d.write(detail_src)
    mapeo_ui = "".join([f"        DISPLAY r_{t_maestro}.{c['nombre']} TO formonly.{c['nombre']}\n" for c in campos_m])
    with open("midlevel.4gl", "w") as f_mid: f_mid.write(f'DATABASE pais_legacy\nGLOBALS "globals.4gl"\nFUNCTION consultar_{modulo}()\n    DEFINE l_id INTEGER\n    OPEN FORM f_{modulo} FROM "{modulo}"\n    DISPLAY FORM f_{modulo}\n    PROMPT "Ingrese la PK a consultar: " FOR l_id\n    SELECT * INTO r_{t_maestro}.* FROM {t_maestro} WHERE {pk_campo} = l_id\n    IF status = 0 THEN\n        CALL refrescar_vista_vinculada(l_id)\n{mapeo_ui}        DISPLAY ARRAY arr_detalles TO s_detalles.*\n        ERROR "[FourGen] Sincronizado."\n    ELSE\n        ERROR "❌ NO ENCONTRADO."\n    END IF\n    CLOSE FORM f_{modulo}\nEND FUNCTION\n')
    print("💎 [fg.code] Suite MBD exportada con éxito.")

def fg_compile(json_path):
    with open(json_path, "r") as f_in: data = json.load(f_in)
    modulo = data["modulo"]
    print("==================================================================")
    print(f"⚡ [fg.compile] COMPILACIÓN EN CADENA: PROCESANDO {modulo.upper()}")
    print("==================================================================")
    subprocess.run(["4glpc", f"{modulo}.per"])
    if os.path.exists("look_state.per"): subprocess.run(["4glpc", "look_state.per"])
    lista_fuentes = ["globals.4gl", "main.4gl", "header.4gl", "detail.4gl", "midlevel.4gl"]
    res_link = subprocess.run(["4glpc"] + lista_fuentes + ["-o", f"{modulo}.exe"], capture_output=True, text=True)
    if res_link.returncode == 0: print(f"🎉 ¡ÉXITO! Binario Generado: ./{modulo}.exe")
    else: print("❌ ERROR en el Linker:", res_link.stderr)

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

