const express = require('express');
const http = require('http');
const WebSocket = require('ws');
const pty = require('node-pty'); // o 'pty.js' dependiendo del paso 1

const app = express();
const server = http.createServer(app);
const wss = new WebSocket.Server({ server });

// Servir la página web que verá tu cliente
app.get('/', (req, res) => {
    res.send(`
        <!DOCTYPE html>
        <html>
        <head>
            <title>Mi Producto Cloud 4GL</title>
            <link rel="stylesheet" href="https://jsdelivr.net" />
            <script src="https://jsdelivr.net"></script>
        </head>
        <body style="background:#000; margin:0; padding:20px;">
            <h1 style="color:#fff; font-family:sans-serif; font-size:18px;">Modernizador Cloud Informix 4GL</h1>
            <div id="terminal"></div>
            <script>
                const term = new Terminal({ corsorBlink: true, rows: 24, cols: 80 });
                term.open(document.getElementById('terminal'));
                
                // Conectarse al WebSocket de tu servidor en GitHub Codespaces
                const socket = new WebSocket('ws://' + window.location.host);
                
                socket.onmessage = (event) => {
                    // Recibir los datos de Aubit4GL y pintarlos de forma moderna
                    term.write(event.data);
                };
                
                term.onData(data => {
                    // Enviar las teclas que presiona el usuario en la web hacia Aubit4GL
                    socket.send(data);
                });
            </script>
        </body>
        </html>
    `);
});

wss.on('connection', (ws) => {
    console.log('Cliente Web Conectado desde el Navegador');

    // Ejecutar tu aplicación 4GL de forma segura dentro de un ambiente TUI controlado
    const aubitProc = pty.spawn('./test_cloud.ax', [], {
        name: 'xterm-color',
        cols: 80,
        rows: 24,
        cwd: process.cwd(),
        env: { ...process.env, A4GL_UI: 'TUI' }
    });

    // Cuando Aubit pinte algo en pantalla, lo mandamos al navegador web por el WebSocket
    aubitProc.on('data', (data) => {
        ws.send(data);
    });

    // Cuando el usuario presiona una tecla en la web, se la mandamos al binario de Aubit
    ws.on('message', (msg) => {
        aubitProc.write(msg.toString());
    });

    ws.on('close', () => {
        aubitProc.kill();
    });
});

// Registrar el puerto 3000 para abrirlo en la web
server.listen(3000, () => {
    console.log('Servidor en la Nube corriendo en http://localhost:3000');
});

