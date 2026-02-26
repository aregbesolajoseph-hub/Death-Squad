-- DeathSquadron_Core.lua
-- Place this in ServerScriptService

local HttpService = game:GetService("HttpService")
local Players = game:GetService("Players")
local ReplicatedStorage = game:GetService("ReplicatedStorage")

-- CONFIGURATION
local API_URL = "https://api.deathsquadron.com/" -- Your Python Backend URL
local TRADING_THRESHOLD = 0.4 -- 40% Value Difference Rule

-- 1. DATA & FOLDERS SETUP
Players.PlayerAdded:Connect(function(player)
	-- Create PlayerData Folder
	local data = Instance.new("Folder")
	data.Name = "PlayerData"
	data.Parent = player

	local frags = Instance.new("IntValue", data)
	frags.Name = "Fragments"
	
	local Dollars = Instance.new("IntValue", player:WaitForChild("leaderstats"))
	Dollars.Name = "Dollars"

	-- 2. SECURITY: GLOBAL BAN CHECK (Python Bridge)
	local success, result = pcall(function()
		return HttpService:JSONDecode(HttpService:GetAsync(API_URL .. "check-ban?id=" .. player.UserId))
	end)

	if success and result.is_banned then
		player:Kick("\n[DEATH SQUADRON GLOBAL BAN]\nReason: " .. result.reason)
	end
end)

-- 3. ECONOMY: STACKABLE MULTIPLIER (Weekend + VIP)
function getMultiplier(player)
	local mult = 1
	-- Weekend Check (Sat/Sun)
	local day = os.date("!*t").wday
	if day == 1 or day == 7 then mult *= 2 end
	
	-- VIP Gamepass Check
	if player:GetAttribute("IsVIP") then mult *= 2 end
	
	-- AFK Zen Area Check
	if player:GetAttribute("InZenArea") then mult *= 2 end
	
	return mult
end

-- 4. TRADING SYSTEM: 40% VALUE LOGIC
local function validateTrade(player1OfferValue, player2OfferValue)
	local diff = math.abs(player1OfferValue - player2OfferValue)
	local maxAllowedDiff = math.max(player1OfferValue, player2OfferValue) * TRADING_THRESHOLD
	
	if diff <= maxAllowedDiff then
		return true -- Trade is Fair
	else
		return false -- Trade Unfair (Anti-Scam)
	end
end

-- 5. ADMIN SYSTEM: EXECUTIONER COMMANDS
ReplicatedStorage.AdminAction.OnServerEvent:Connect(function(player, action, target)
	-- Verify Admin Status via Python or UserId list
	if player:GetAttribute("IsAdmin") then
		if action == "Kill" and target then
			target.Character.Humanoid.Health = 0
		elseif action == "GlobalBan" and target then
			-- Send Ban Request to Python Backend
			HttpService:PostAsync(API_URL .. "add-ban", HttpService:JSONEncode({
				userId = target.UserId,
				reason = "Admin Execution"
			}))
			target:Kick("You have been Globally Banned by an Admin.")
		end
	end
end)

-- 6. GLOBAL FRUIT STOCK SYNC
task.spawn(function()
	while true do
		local success, stock = pcall(function()
			return HttpService:JSONDecode(HttpService:GetAsync(API_URL .. "get-stock"))
		end)
		
		if success then
			ReplicatedStorage.UpdateShop:FireAllClients(stock)
		end
		task.wait(3600) -- Refresh every 1 hour
	end
end) 
local Pups = {
	["Missle"] = {Value = 5000, Rarity = "Common"},
	["Buddha"] = {Value = 1200000, Rarity = "Legendary"},
	["Fox"] = {Value = 8000000, Rarity = "Mythical"}
}
return Pups