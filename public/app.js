function updateStatus() {
    fetch('/api/health')
        .then(response => {
            if (!response.ok) throw new Error('Engine unresponsive');
            return response.json();
        })
        .then(data => {
            const dot = document.querySelector('.status-dot');
            const statusText = document.getElementById('server-status');
            if (dot && statusText) {
                dot.classList.add('online');
                statusText.textContent = data.engine + ' Online (' + data.status + ')';
            }
        })
        .catch(err => {
            const statusText = document.getElementById('server-status');
            if (statusText) {
                statusText.textContent = 'Offline / Connecting...';
            }
        });
}

function testEndpoint(endpoint) {
    const consoleOutput = document.getElementById('console-output');
    consoleOutput.textContent = 'Sending request to ' + endpoint + '...';

    const startTime = performance.now();
    fetch(endpoint)
        .then(async response => {
            const elapsed = (performance.now() - startTime).toFixed(1);
            const text = await response.text();
            consoleOutput.textContent =
                'Status: ' + response.status + ' ' + response.statusText +
                '\nTime: ' + elapsed + ' ms' +
                '\nHeaders: ' + response.headers.get('content-type') +
                '\n\n' + text;
        })
        .catch(err => {
            consoleOutput.textContent = 'Network Error: ' + err.message;
        });
}

document.addEventListener('DOMContentLoaded', () => {
    updateStatus();
    console.log('AetherNet interactive console initialized.');
});

