const express = require('express');
const cors = require('cors');
const { spawn } = require('child_process');
const readline = require('readline');
const path = require('path');

const app = express();
const PORT = 3000;

app.use(cors());
app.use(express.json());

// Determine path to the executable
const exePath = path.join(__dirname, '..', 'inventory.exe');

// Start the C++ engine in API mode
const engineProcess = spawn(exePath, ['--api'], {
    cwd: path.join(__dirname, '..') // Run in parent directory so it finds inventory.csv
});

engineProcess.stderr.on('data', (data) => {
    console.error(`C++ Engine Error: ${data}`);
});

engineProcess.on('close', (code) => {
    console.log(`C++ Engine exited with code ${code}`);
});

// Setup readline to parse responses line-by-line
const rl = readline.createInterface({
    input: engineProcess.stdout,
    terminal: false
});

// A queue to handle concurrent requests linearly
const requestQueue = [];

rl.on('line', (line) => {
    if (requestQueue.length > 0) {
        const { resolve, reject } = requestQueue.shift();
        try {
            const data = JSON.parse(line);
            resolve(data);
        } catch (err) {
            // If not valid JSON, just resolve the string
            console.log("Raw response:", line);
            resolve({ raw: line });
        }
    }
});

function sendCommand(cmdStr) {
    return new Promise((resolve, reject) => {
        requestQueue.push({ resolve, reject });
        engineProcess.stdin.write(cmdStr + '\n');
    });
}

// REST API Endpoints

app.get('/api/inventory', async (req, res) => {
    try {
        const data = await sendCommand('GET_ALL');
        res.json(data);
    } catch (err) {
        res.status(500).json({ error: err.message });
    }
});

app.get('/api/inventory/:id', async (req, res) => {
    try {
        const data = await sendCommand(`GET_ID ${req.params.id}`);
        res.json(data);
    } catch (err) {
        res.status(500).json({ error: err.message });
    }
});

app.post('/api/inventory', async (req, res) => {
    const { name, qty, price, category } = req.body;
    try {
        const data = await sendCommand(`ADD "${name}" ${qty} ${price} "${category}"`);
        res.json(data);
    } catch (err) {
        res.status(500).json({ error: err.message });
    }
});

app.delete('/api/inventory/:id', async (req, res) => {
    try {
        const data = await sendCommand(`DELETE ${req.params.id}`);
        res.json(data);
    } catch (err) {
        res.status(500).json({ error: err.message });
    }
});

app.put('/api/inventory/:id/qty', async (req, res) => {
    const { qty } = req.body;
    try {
        const data = await sendCommand(`UPDATE_QTY ${req.params.id} ${qty}`);
        res.json(data);
    } catch (err) {
        res.status(500).json({ error: err.message });
    }
});

app.put('/api/inventory/:id/price', async (req, res) => {
    const { price } = req.body;
    try {
        const data = await sendCommand(`UPDATE_PRICE ${req.params.id} ${price}`);
        res.json(data);
    } catch (err) {
        res.status(500).json({ error: err.message });
    }
});

app.post('/api/inventory/undo', async (req, res) => {
    try {
        const data = await sendCommand(`UNDO`);
        res.json(data);
    } catch (err) {
        res.status(500).json({ error: err.message });
    }
});

app.get('/api/restock', async (req, res) => {
    try {
        const data = await sendCommand(`GET_RESTOCK`);
        res.json(data);
    } catch (err) {
        res.status(500).json({ error: err.message });
    }
});

app.post('/api/restock/process', async (req, res) => {
    try {
        const data = await sendCommand(`PROCESS_RESTOCK`);
        res.json(data);
    } catch (err) {
        res.status(500).json({ error: err.message });
    }
});

app.listen(PORT, () => {
    console.log(`Backend server running on http://localhost:${PORT}`);
});
