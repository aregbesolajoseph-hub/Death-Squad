from flask import Flask, render_template_string, jsonify, request
import random
import datetime

app = Flask(__name__)

# --- 1. GLOBAL DATABASE (The Memory) ---
data_store = {
    "banned_users": [1234567, 8901234],
    "staff_ids": [555666],
    "pup_pool": [
        {"name": "Rocket", "value": 5000, "rarity": "Common", "weight": 70},
        {"name": "Buddha", "value": 1200000, "rarity": "Legendary", "weight": 10},
        {"name": "Kitsune", "value": 8000000, "rarity": "Mythical", "weight": 1}
    ]
}

# --- 2. GAME LOGIC (The Brain) ---
def get_current_stock():
    """Generates a seeded stock that changes every hour."""
    seed = datetime.datetime.now().strftime("%Y%m%d%H")
    random.seed(seed)
    return random.choices(
        data_store["pup_pool"], 
        weights=[p["weight"] for p in data_store["pup_pool"]], 
        k=3
    )

# --- 3. API ENDPOINTS (The Nervous System) ---
@app.route('/api/check_join/<int:user_id>')
def check_join(user_id):
    if user_id in data_store["banned_users"]:
        return jsonify({"status": "BANNED", "reason": "Global Blacklist"}), 403
    return jsonify({"status": "AUTHORIZED"})

@app.route('/api/stock')
def stock():
    return jsonify(get_current_stock())

# --- 4. THE FRONTEND (The Face) ---
@app.route('/')
def index():
    # Integrated HTML/CSS/JS for the HUD and Patch Notes
    html_template = """
    <!DOCTYPE html>
    <html>
    <head>
        <title>Death Squadron | Official Hub</title>
        <style>
            body { background: #0a0a0c; color: white; font-family: sans-serif; text-align: center; }
            .hud { border: 2px solid #ff4d4d; padding: 20px; display: inline-block; margin-top: 50px; background: #16161a; border-radius: 10px; }
            .stock-item { color: #ffd700; font-weight: bold; margin: 10px; }
            .timer { color: #8a2be2; font-size: 1.2rem; margin-top: 15px; }
        </style>
    </head>
    <body>
        <h1>DEATH SQUADRON: THE AWAKENING</h1>
        <div class="hud">
            <h2>GLOBAL FRUIT STOCK</h2>
            <div id="stock-list">Loading current rotation...</div>
            <div class="timer" id="countdown">Next Rotation: 00:00</div>
        </div>

        <script>
            async function updateHUD() {
                const response = await fetch('/api/stock');
                const data = await response.json();
                document.getElementById('stock-list').innerHTML = data.map(p => 
                    `<div class="stock-item">${p.name} (${p.rarity}) - $${p.value.toLocaleString()}</div>`
                ).join('');
            }

            function startTimer() {
                setInterval(() => {
                    const now = new Date();
                    const mins = 59 - now.getMinutes();
                    const secs = 59 - now.getSeconds();
                    document.getElementById('countdown').innerText = `Next Rotation: ${mins}:${secs < 10 ? '0' : ''}${secs}`;
                    if (mins === 0 && secs === 0) updateHUD();
                }, 1000);
            }

            updateHUD();
            startTimer();
        </script>
    </body>
    </html>
    """
    return render_template_string(html_template)

if __name__ == '__main__':
    # Run the full-stack server
    app.run(debug=True, port=5000)