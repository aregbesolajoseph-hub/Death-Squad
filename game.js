const express = require('express');
const app = express();
const port = 3000;

// 1. Global Data Stores
const BANNED_USERS = [1234567, 8901234];
const PUP_POOL = [
    { name: "Rocket", weight: 50, value: 5000 },
    { name: "Buddha", weight: 10, value: 1200000 },
    { name: "Kitsune", weight: 1, value: 8000000 }
];

// 2. Global Stock Logic (1-Hour Rotation)
function getGlobalStock() {
    const hourSeed = new Date().getHours();
    // Simple deterministic pseudo-random selection based on the hour
    const stockIndex = hourSeed % PUP_POOL.length;
    return [PUP_POOL[stockIndex], PUP_POOL[(stockIndex + 1) % PUP_POOL.length]];
}

// 3. API Endpoints for the Game
app.get('/api/check-access/:id', (req, res) => {
    const userId = parseInt(req.params.id);
    if (BANNED_USERS.includes(userId)) {
        return res.json({ status: "BANNED", reason: "Global Blacklist" });
    }
    res.json({ status: "AUTHORIZED" });
});

app.get('/api/stock', (req, res) => {
    res.json(getGlobalStock());
});

app.listen(port, () => console.log(`Death Squadron Backend running on port ${port}`));