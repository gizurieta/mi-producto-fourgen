import os
import sys
import json
import select
from http.server import HTTPServer, BaseHTTPRequestHandler

# Intentar abrir los descriptores de las tuberías creadas de forma no bloqueante
fd_out = os.open('/workspace/4gl_out', os.O_RDONLY | os.O_NONBLOCK)
fd_in = os.open('/workspace/4gl_in', os.O_WRONLY | os.O_NONBLOCK)

class CodespacesFIFOHandler(BaseHTTPRequestHandler):
    def log_message(self, format, *args):
        return # Apagar logs redundantes

    def do_GET(self):
        # 1. Servir el Frontend HTML/JS integrado
        if self.path == '/':
            self.send_response(200)
            self.send_header('Content-type', 'text/html; charset=utf-8')
            self.end_headers()
            
            html = """
            <!DOCTYPE html>
            <html lang="es">
            <head>
                <meta charset="UTF-8">
                <title>Modernizador Cloud Informix 4GL</title>
                <link rel="stylesheet" href="https://jsdelivr.net" />
                <script src="https://jsdelivr.net"></script>
            </head>
            <body style="background:#111217; margin:0; padding:20px; font-family:sans-serif;">
                <div style="max-width:800px; margin:0 auto;">
                    <h1 style="color:#fff; font-size:20px; margin-bottom:5px;">Ecosistema Web Legacy 4GL</h1>
                    <p style="color:#888; font-size:12px; margin-top:0; margin-bottom:20px;">Costa Rica Pilot Market Engine</p>
                    <div id="terminal" style="border: 2px solid #333; border-radius:4px; padding:10px; background:#000;"></div>
                </div>
                <script>
                    const term = new Terminal({ cursorBlink: true, rows: 24, cols: 80 });
                    term.open(document.getElementById('terminal'));
                    
                    // Polling de alta velocidad leyendo la tubería desacoplada
                    async function fetchScreen() {
                        try {
                            const res = await fetch('/data');
                            const data = await res.json();
                            if (data.output) {
                                term.write(data.output);
                            }
                        } catch (e) {}
                        setTimeout(fetchScreen, 50); 
                    }
                    
                    term.onData(data => {
                        fetch('/input', {
                            method: 'POST',
                            body: JSON.stringify({ key: data }),
                            headers: { 'Content-Type': 'application/json' }
                        });
                    });
                    
                    fetchScreen();
                </script>
            </body>
            </html>
            """
            self.wfile.write(html.encode('utf-8'))
            
        # 2. Leer los datos de pantalla acumulados en la tubería FIFO
        elif self.path == '/data':
            self.send_response(200)
            self.send_header('Content-type', 'application/json')
            self.end_headers()
            
            output_text = ""
            try:
                # Comprobar disponibilidad de datos sin congelar a Python
                r, w, x = select.select([fd_out], [], [], 0.005)
                if fd_out in r:
                    output_text = os.read(fd_out, 4096).decode('utf-8', errors='ignore')
            except Exception:
                pass
                
            self.wfile.write(json.dumps({"output": output_text}).encode('utf-8'))

    def do_POST(self):
        # 3. Escribir las teclas enviadas por la web dentro de la tubería de entrada
        if self.path == '/input':
            content_length = int(self.headers['Content-Length'])
            post_data = self.rfile.read(content_length)
            data = json.loads(post_data.decode('utf-8'))
            
            try:
                os.write(fd_in, data['key'].encode('utf-8'))
            except Exception:
                pass
                
            self.send_response(200)
            self.end_headers()
            self.wfile.write(b'{"status":"ok"}')

if __name__ == '__main__':
    # El servidor HTTP responde de inmediato de forma independiente
    server_address = ('0.0.0.0', 3000)
    httpd = HTTPServer(server_address, CodespacesFIFOHandler)
    
    print("\n==================================================")
    print("🚀 SERVIDOR WEB FIFO SEGURO ONLINE")
    print("👉 Acceso Cloud en: http://127.0.0.1:3000")
    print("==================================================\n")
    sys.stdout.flush()
    
    try:
        httpd.serve_forever()
    except KeyboardInterrupt:
        os.close(fd_out)
        os.close(fd_in)

