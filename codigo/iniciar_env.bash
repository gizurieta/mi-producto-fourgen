# 1. Apaga el entorno actual
docker compose down

# 2. Levanta el nuevo contenedor (este proceso tardará unos 20 segundos instalando Streamlit en segundo plano)
docker compose up -d

# 3. Entra a la terminal del contenedor
docker compose exec aubit_compiler bash
