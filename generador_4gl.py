import json

def generar_codigo_4gl(json_path):
    # 1. Leer los metadatos del módulo
    with open(json_path, 'r') as f:
        data = json.load(f)
    
    modulo = data["modulo"]
    tabla = data["tabla"]
    campos = data["campos"]
    
    # 2. Iniciar la construcción del archivo de texto .4gl
    lineas = []
    lineas.append(f"# Generado automaticamente por tu software tipo Fourgen")
    lineas.append(f"DATABASE mi_base_datos\n")
    
    # 3. Bloque MAIN principal
    lineas.append("MAIN")
    lineas.append(f"    DEFINE l_status INTEGER")
    lineas.append(f"    ")
    lineas.append(f"    DISPLAY \"Iniciando modulo de {modulo}...\"")
    lineas.append(f"    CALL menu_{modulo}()")
    lineas.append("END MAIN\n")
    
    # 4. Bloque de Función de Menú / Lógica de negocio
    lineas.append(f"FUNCTION menu_{modulo}()")
    lineas.append("    MENU \" MANTENIMIENTO DE CLIENTES \"")
    lineas.append("        COMMAND \"Agregar\" \"Insertar nuevo registro\"")
    lineas.append(f"            CALL insertar_{modulo}()")
    lineas.append("        COMMAND \"Salir\" \"Regresar al menu anterior\"")
    lineas.append("            EXIT MENU")
    lineas.append("    END MENU")
    lineas.append("END FUNCTION\n")
    
    # 5. Bloque de Función para Insertar Datos
    lineas.append(f"FUNCTION insertar_{modulo}()")
    lineas.append(f"    DEFINE r_{tabla} RECORD LIKE {tabla}.*")
    lineas.append(f"    ")
    lineas.append(f"    # Aqui tu motor conectara visualmente con el formulario web en el futuro")
    lineas.append(f"    DISPLAY \"Abriendo formulario de captura para {tabla}...\"")
    
    # Ejemplo de asignacion de valores por defecto detectados en el JSON
    for c in campos:
        if c.get("defecto") == "TODAY":
            lineas.append(f"    LET r_{tabla}.{c['nombre']} = TODAY")
            
    lineas.append(f"    ")
    lineas.append(f"    INSERT INTO {tabla} VALUES (r_{tabla}.*)")
    lineas.append("END FUNCTION")
    
    # 6. Guardar el archivo final de Informix 4GL
    nombre_archivo = f"{modulo}.4gl"
    with open(nombre_archivo, 'w') as f_out:
        f_out.write("\n".join(lineas))
        
    print(f"✅ ¡Exito! Archivo de codigo fuente '{nombre_archivo}' generado perfectamente.")

# Ejecutar el generador
if __name__ == "__main__":
    # Asegúrate de crear el archivo 'modulo_clientes.json' en la misma carpeta antes de correrlo
    generar_codigo_4gl('modulo_clientes.json')
