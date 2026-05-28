import streamlit as st
import json
import subprocess
import os

st.set_page_config(layout="wide", page_title="Fourgen AI - Developer Studio")
st.title("🚀 Fourgen-AI: Enterprise Code Generator Studio")

st.sidebar.header("🗄️ Metadatos de la Tabla (CASE Tool)")
modulo = st.sidebar.text_input("Nombre del Módulo", "clientes")
tabla = st.sidebar.text_input("Nombre de la Tabla SQL", "clientes_t")

st.sidebar.subheader("🔗 Configuración de Lookups")
activar_lookup = st.sidebar.checkbox("¿Enlazar este módulo a tabla de ayuda?", True)

metadatos = {
    "modulo": modulo,
    "tabla": tabla,
    "campos": [
        {"nombre": "id_cliente", "tipo": "SERIAL", "llave": "PRIMARY"},
        {"nombre": "nombre", "tipo": "CHAR(50)", "requerido": True},
        {"nombre": "telefono", "tipo": "CHAR(15)", "requerido": False}
    ]
}

if activar_lookup:
    metadatos["campos"].append({
        "nombre": "id_pais",
        "tipo": "INTEGER",
        "lookup": {"tabla": "paises_t", "pk": "id_pais"}
    })

with open("modulo_actual.json", "w") as f:
    json.dump(metadatos, f, indent=2)

# Importación dinámica del generador local
from generador_4gl import generar_producto_fourgen
pantalla_per, codigo_4gl, extras = generar_producto_fourgen("modulo_actual.json")

with open(f"{modulo}.per", "w") as f: f.write(pantalla_per)
with open(f"{modulo}.4gl", "w") as f: f.write(codigo_4gl)

st.sidebar.markdown("---")
st.sidebar.subheader("⚙️ Acciones del Compilador")

if st.sidebar.button("⚡ Compilar Módulo Automático", use_container_width=True):
    with st.spinner("Compilando recursos..."):
        try:
            # 💡 CLAVE DE LA SOLUCIÓN: Copiamos el entorno actual de Docker y aseguramos las credenciales de la BD
            env_compilacion = os.environ.copy()
            env_compilacion["A4GL_SQLTYPE"] = "pg8"
            env_compilacion["PGHOST"] = "db_pruebas"
            env_compilacion["PGPORT"] = "5432"
            env_compilacion["PGDATABASE"] = "pais_legacy"
            env_compilacion["PGUSER"] = "postgres"
            env_compilacion["PGPASSWORD"] = "fourgen_pwd"

            # 1. Compilar pantalla principal
            subprocess.run(["4glpc", f"{modulo}.per"], capture_output=True, env=env_compilacion)
            
            # 2. Compilar subpantalla de lookup si está activa
            if activar_lookup:
                subprocess.run(["4glpc", "look_paises_t.per"], capture_output=True, env=env_compilacion)
            
            # 3. Compilar el binario ejecutable final pasándole el entorno de red de Docker
            res_4gl = subprocess.run(
                ["4glpc", f"{modulo}.4gl", "-o", f"{modulo}.exe"], 
                capture_output=True, 
                text=True, 
                env=env_compilacion
            )
            
            if res_4gl.returncode == 0:
                st.sidebar.success("🎉 ¡Módulo y subpantallas compiladas con éxito!")
                st.balloons()
            else:
                st.sidebar.error("❌ Fallo en la Lógica")
                with st.expander("Ver logs detallados (.err)", expanded=True):
                    st.code(res_4gl.stderr if res_4gl.stderr else res_4gl.stdout)
        except Exception as e:
            st.sidebar.error(f"Error de sistema: {str(e)}")

# Renderizar pestañas en la web
tab1, tab2, tab3 = st.tabs(["🎨 Pantalla Principal", "⚙️ Lógica .4gl", "🔍 Componentes Satélites (Lookups)"])

with tab1:
    st.code(pantalla_per, language="text")
with tab2:
    st.code(codigo_4gl, language="pascal")
with tab3:
    for nombre_arc, contenido_arc in extras.items():
        st.caption(f"**{nombre_arc}**")
        st.code(contenido_arc, language="text")

