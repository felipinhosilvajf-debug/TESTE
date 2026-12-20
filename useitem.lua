itemsFunctions = {}
local activeWeapons = {}
local activeSoundTimers = {}
local playerSkates = {}

local weaponConfigs = {
    taser = { id = 23, ammo = "municao9mm" },
    m4 = { id = 31, ammo = "municao762" },
    mp5 = { id = 29, ammo = "municao556" },
    ak47 = { id = 30, ammo = "municao762" },
    doze = { id = 25, ammo = "municao12mm" },
    glock = { id = 22, ammo = "municao9mm" },
    deagle = { id = 24, ammo = "municao9mm" },
    tec9 = { id = 32, ammo = "municao556" },
    sniper = { id = 34, ammo = "municao50" },
    cacetete = { id = 3, ammo = nil },
    socoingles = { id = 1, ammo = nil },
    faca = { id = 4, ammo = nil }
}

local weaponByWeaponId = {}
for name, data in pairs(weaponConfigs) do
    weaponByWeaponId[data.id] = { name = name, ammo = data.ammo }
end

local foodAndDrinks = {
    hamburguer = { data = "bpc.fome", type = "food", object = 2703, increase = 30 },
    batatafrita = { data = "bpc.fome", type = "food", object = 2703, increase = 30 },
    crepe = { data = "bpc.fome", type = "food", object = 2703, increase = 30 },
    paodesal = { data = "bpc.fome", type = "food", object = 2703, increase = 30 },
    sushi = { data = "bpc.fome", type = "food", object = 2703, increase = 20 },
    lasanha = { data = "bpc.fome", type = "food", object = 2703, increase = 30 },
    nestlechocolate = { data = "bpc.fome", type = "food", object = 2703, increase = 10 },
    tirascrocantes = { data = "bpc.fome", type = "food", object = 2703, increase = 15 },
    minifrangos = { data = "bpc.fome", type = "food", object = 2703, increase = 25 },
    hotdog = { data = "bpc.fome", type = "food", object = 2703, increase = 35 },
    heineken = { data = "bpc.sede", type = "drink", object = 2601, increase = 30 },
    bebidacluck = { data = "bpc.sede", type = "drink", object = 2601, increase = 40 },
    redbull = { data = "bpc.sede", type = "drink", object = 2601, increase = 30 },
    cocacola = { data = "bpc.sede", type = "drink", object = 2601, increase = 40 },
    jackdaniels = { data = "bpc.sede", type = "drink", object = 2601, increase = 30 },
    agua = { data = "bpc.sede", type = "drink", object = 2601, increase = 30 },
    sprite = { data = "bpc.sede", type = "drink", object = 2601, increase = 40 },
    whitepay = { data = "bpc.sede", type = "drink", object = 2601, increase = 30 },
    cerveja = { data = "bpc.sede", type = "drink", object = 2601, increase = 30 },
    sucodelaranja = { data = "bpc.sede", type = "drink", object = 2601, increase = 30 }
}

-- ============================================================
-- Itens de Comida e Bebida
-- ============================================================
for itemName, foodData in pairs(foodAndDrinks) do
    itemsFunctions[itemName] = function(player, item)
        local curValue = tonumber(getElementData(player, foodData.data)) or 0
        if curValue >= 90 then
            local msg = (foodData.type == "drink") and "Você não está com sede." or "Você não está com fome."
            triggerClientEvent(player, "inventory:notify", resourceRoot, msg, "error")
            return false
        end

        if not takePlayerItem(player, item, 1) then
            return false
        end

        local px, py, pz = getElementPosition(player)
        local obj = createObject(foodData.object, px, py, pz)
        if isElement(obj) then
            setElementDimension(obj, getElementDimension(player))
            setElementInterior(obj, getElementInterior(player))
            if getResourceFromName("pAttach") and getResourceState(getResourceFromName("pAttach")) == "running" then
                if foodData.type == "drink" then
                    exports.pAttach:attach(obj, player, 36, 0.04, 0.01, 0.01, 10.8, -169.2, 0)
                else
                    exports.pAttach:attach(obj, player, 26, 0, 0.07, 0, 18, 0, -100)
                end
            else
                attachElements(obj, player, 0.2, 0.2, 0.3)
            end
        end

        if foodData.type == "drink" then
            setPedAnimation(player, "vending", "vend_drink_p", 3500, false, false, false, false)
        else
            setPedAnimation(player, "food", "eat_burger", 3500, false, false, false, false)
        end

        triggerClientEvent(player, "inventory:itemSound", resourceRoot, foodData.type, px, py, pz)

        setTimer(function()
            if isElement(obj) then
                if getResourceFromName("pAttach") and getResourceState(getResourceFromName("pAttach")) == "running" then
                    exports.pAttach:detach(obj)
                end
                destroyElement(obj)
            end
            if isElement(player) then
                setPedAnimation(player)
                local currentStat = tonumber(getElementData(player, foodData.data)) or 0
                setElementData(player, foodData.data, math.min(100, currentStat + foodData.increase))
                local name = cfg.items[item] and cfg.items[item].name or item
                triggerClientEvent(player, "inventory:notify", resourceRoot, "Você consumiu " .. name .. ".", "success")
            end
        end, 3000, 1)

        return true
    end
end

-- ============================================================
-- Mochilas (Expansão de Capacidade)
-- ============================================================
itemsFunctions["mochilamedia"] = function(player, item)
    local curMax = getPlayerData(player) and tonumber(getPlayerData(player).max_weight) or 30
    local targetMax = cfg.maxWeight and tonumber(cfg.maxWeight['Média']) or 50
    if curMax >= targetMax then
        triggerClientEvent(player, "inventory:notify", resourceRoot, "Sua mochila já possui capacidade igual ou superior a esta.", "info")
        return false
    end
    if not takePlayerItem(player, item, 1) then
        return false
    end
    setPlayerInventoryWeight(player, targetMax)
    triggerClientEvent(player, "inventory:notify", resourceRoot, "Capacidade da mochila aumentada para " .. targetMax .. " kg.", "success")
    return true
end

itemsFunctions["mochilagrande"] = function(player, item)
    local curMax = getPlayerData(player) and tonumber(getPlayerData(player).max_weight) or 30
    local targetMax = cfg.maxWeight and tonumber(cfg.maxWeight['Grande']) or 80
    if curMax >= targetMax then
        triggerClientEvent(player, "inventory:notify", resourceRoot, "Sua mochila já possui capacidade igual ou superior a esta.", "info")
        return false
    end
    if not takePlayerItem(player, item, 1) then
        return false
    end
    setPlayerInventoryWeight(player, targetMax)
    triggerClientEvent(player, "inventory:notify", resourceRoot, "Capacidade da mochila aumentada para " .. targetMax .. " kg.", "success")
    return true
end

-- ============================================================
-- Cuidados Médicos e Colete
-- ============================================================
itemsFunctions["kitmedico50"] = function(player, item)
    local hp = getElementHealth(player)
    if hp >= 100 then
        triggerClientEvent(player, "inventory:notify", resourceRoot, "Sua saúde já está cheia.", "info")
        return false
    end
    if not takePlayerItem(player, item, 1) then
        return false
    end
    setPedAnimation(player, "BOMBER", "bom_plant", 3000, false, false, false, false)
    setTimer(function()
        if isElement(player) and not isPedDead(player) then
            setElementHealth(player, math.min(100, hp + 50))
            setPedAnimation(player)
            triggerClientEvent(player, "inventory:notify", resourceRoot, "Você recuperou 50% de vida.", "success")
        end
    end, 3000, 1)
    return true
end

itemsFunctions["kitmedico100"] = function(player, item)
    local hp = getElementHealth(player)
    if hp >= 100 then
        triggerClientEvent(player, "inventory:notify", resourceRoot, "Sua saúde já está cheia.", "info")
        return false
    end
    if not takePlayerItem(player, item, 1) then
        return false
    end
    setPedAnimation(player, "BOMBER", "bom_plant", 4000, false, false, false, false)
    setTimer(function()
        if isElement(player) and not isPedDead(player) then
            setElementHealth(player, 100)
            setPedAnimation(player)
            triggerClientEvent(player, "inventory:notify", resourceRoot, "Vida restaurada completamente.", "success")
        end
    end, 4000, 1)
    return true
end

itemsFunctions["coletebalistico"] = function(player, item)
    if getPedArmor(player) >= 99 then
        triggerClientEvent(player, "inventory:notify", resourceRoot, "Você já está com colete completo.", "info")
        return false
    end
    if not takePlayerItem(player, item, 1) then
        return false
    end
    setPedAnimation(player, "POLICE", "CopTraf_Stop", 3000, false, false, false, false)
    setTimer(function()
        if isElement(player) and not isPedDead(player) then
            setPedArmor(player, 100)
            setPedAnimation(player)
            triggerClientEvent(player, "inventory:notify", resourceRoot, "Colete equipado com sucesso.", "success")
        end
    end, 3000, 1)
    return true
end

-- ============================================================
-- Utilitários Automotivos (Gasolina, Reparo, Nitro)
-- ============================================================
function getNearestVehicle(player, maxDist)
    local px, py, pz = getElementPosition(player)
    local nearest, minDist = nil, maxDist or 5
    for _, v in ipairs(getElementsByType("vehicle")) do
        local vx, vy, vz = getElementPosition(v)
        local d = getDistanceBetweenPoints3D(px, py, pz, vx, vy, vz)
        if d < minDist then
            nearest = v
            minDist = d
        end
    end
    return nearest
end

itemsFunctions["gasolina"] = function(player, item)
    if isPedInVehicle(player) then
        triggerClientEvent(player, "inventory:notify", resourceRoot, "Saia do veículo para abastecer!", "error")
        return false
    end
    local veh = getNearestVehicle(player, 4.5)
    if not veh then
        triggerClientEvent(player, "inventory:notify", resourceRoot, "Nenhum veículo próximo a você.", "error")
        return false
    end
    local fuel = tonumber(getElementData(veh, "fuel")) or 100
    if fuel >= 95 then
        triggerClientEvent(player, "inventory:notify", resourceRoot, "O veículo já está abastecido.", "info")
        return false
    end
    if not takePlayerItem(player, item, 1) then
        return false
    end
    setPedAnimation(player, "bd_fire", "wash_up", 4000, false, false, false, false)
    triggerClientEvent(player, "inventory:notify", resourceRoot, "Abastecendo veículo...", "info")
    setTimer(function()
        if isElement(veh) then
            setElementData(veh, "fuel", 100)
        end
        if isElement(player) then
            setPedAnimation(player)
            triggerClientEvent(player, "inventory:notify", resourceRoot, "Veículo abastecido com sucesso!", "success")
        end
    end, 4000, 1)
    return true
end

itemsFunctions["kitdereparo"] = function(player, item)
    if isPedInVehicle(player) then
        triggerClientEvent(player, "inventory:notify", resourceRoot, "Saia do veículo para consertá-lo!", "error")
        return false
    end
    local veh = getNearestVehicle(player, 4.5)
    if not veh then
        triggerClientEvent(player, "inventory:notify", resourceRoot, "Nenhum veículo próximo a você.", "error")
        return false
    end
    if getElementHealth(veh) >= 950 then
        triggerClientEvent(player, "inventory:notify", resourceRoot, "O veículo não precisa de conserto.", "info")
        return false
    end
    if not takePlayerItem(player, item, 1) then
        return false
    end
    setPedAnimation(player, "bd_fire", "wash_up", 5000, false, false, false, false)
    triggerClientEvent(player, "inventory:notify", resourceRoot, "Consertando veículo...", "info")
    setTimer(function()
        if isElement(veh) then
            fixVehicle(veh)
        end
        if isElement(player) then
            setPedAnimation(player)
            triggerClientEvent(player, "inventory:notify", resourceRoot, "Veículo consertado com sucesso!", "success")
        end
    end, 5000, 1)
    return true
end

itemsFunctions["nitro"] = function(player, item)
    local veh = getPedOccupiedVehicle(player)
    if not veh then
        triggerClientEvent(player, "inventory:notify", resourceRoot, "Entre em um veículo para instalar o nitro!", "error")
        return false
    end
    if not takePlayerItem(player, item, 1) then
        return false
    end
    if getResourceFromName("bpc_nitro") and getResourceState(getResourceFromName("bpc_nitro")) == "running" then
        exports.bpc_nitro:setVehicleBooster(player, 4)
    else
        addVehicleUpgrade(veh, 1010)
    end
    triggerClientEvent(player, "inventory:notify", resourceRoot, "Nitro instalado no veículo!", "success")
    return true
end

-- ============================================================
-- Pacotes de Munição (Desembalar)
-- ============================================================
local ammoPacks = {
    pacote12mm = "municao12mm",
    pacote9mm = "municao9mm",
    pacote50 = "municao50",
    pacote556 = "municao556",
    pacote762 = "municao762"
}
for packName, ammoName in pairs(ammoPacks) do
    itemsFunctions[packName] = function(player, item)
        if not takePlayerItem(player, item, 1) then
            return false
        end
        local success, err = givePlayerItem(player, ammoName, 300)
        if not success then
            givePlayerItem(player, item, 1)
            triggerClientEvent(player, "inventory:notify", resourceRoot, "Sem espaço suficiente: " .. tostring(err), "error")
            return false
        end
        triggerClientEvent(player, "inventory:notify", resourceRoot, "Você abriu o pacote e recebeu 300x " .. (cfg.items[ammoName] and cfg.items[ammoName].name or ammoName) .. ".", "success")
        return true
    end
end

-- ============================================================
-- Armas e Armamentos
-- ============================================================
function isInventoryItemEquipped(player, itemName)
    local name = getInventoryItemName(itemName)
    if not name or not isElement(player) then return false end
    if activeWeapons[player] then
        for _, wpName in pairs(activeWeapons[player]) do
            if wpName == name then
                return true
            end
        end
    end
    return getInventoryItemName(getElementData(player, "bpc.weaponEquipped")) == name
end

function unequipAllWeapons(player)
    if not isElement(player) then return false end
    if activeWeapons[player] then
        for weaponId, weaponName in pairs(activeWeapons[player]) do
            local cfgData = weaponConfigs[weaponName]
            if cfgData and cfgData.ammo then
                local currentTotalAmmo = getPedTotalAmmo(player, getSlotFromWeapon(weaponId))
                if currentTotalAmmo and currentTotalAmmo > 0 then
                    givePlayerItem(player, cfgData.ammo, currentTotalAmmo)
                end
            end
            takeWeapon(player, weaponId)
        end
    end
    takeAllWeapons(player)
    activeWeapons[player] = {}
    removeElementData(player, "bpc.weaponEquipped")
    return true
end

for weaponName, weaponData in pairs(weaponConfigs) do
    itemsFunctions[weaponName] = function(player, item)
        if isPedDead(player) or getElementData(player, "player.arena") then
            triggerClientEvent(player, "inventory:notify", resourceRoot, "Você não pode equipar armas agora.", "error")
            return false
        end

        activeWeapons[player] = activeWeapons[player] or {}

        -- Se a arma já está equipada: desequipa
        if activeWeapons[player][weaponData.id] then
            if weaponData.ammo then
                local ammoLeft = getPedTotalAmmo(player, getSlotFromWeapon(weaponData.id)) or 0
                if ammoLeft > 0 then
                    givePlayerItem(player, weaponData.ammo, ammoLeft)
                end
            end
            takeWeapon(player, weaponData.id)
            activeWeapons[player][weaponData.id] = nil
            setElementData(player, "bpc.weaponEquipped", next(activeWeapons[player]) or false)
            local itmName = cfg.items[item] and cfg.items[item].name or item
            triggerClientEvent(player, "inventory:notify", resourceRoot, "Você desequipou sua " .. itmName .. ".", "info")
            return true
        end

        -- Se não tem munição para arma de fogo:
        if weaponData.ammo then
            local ammoCount = getPlayerItemQuantity(player, weaponData.ammo)
            if ammoCount < 1 then
                triggerClientEvent(player, "inventory:notify", resourceRoot, "Você não tem munição para esta arma (" .. (cfg.items[weaponData.ammo] and cfg.items[weaponData.ammo].name or weaponData.ammo) .. ").", "error")
                return false
            end
            takePlayerItem(player, weaponData.ammo, ammoCount)
            giveWeapon(player, weaponData.id, ammoCount, true)
        else
            giveWeapon(player, weaponData.id, 1, true)
        end

        activeWeapons[player][weaponData.id] = weaponName
        setElementData(player, "bpc.weaponEquipped", weaponName)
        local itmName = cfg.items[item] and cfg.items[item].name or item
        triggerClientEvent(player, "inventory:notify", resourceRoot, "Você equipou sua " .. itmName .. ".", "success")
        return true
    end
end

itemsFunctions["paraquedas"] = function(player, item)
    if getElementData(player, "player.arena") then return false end
    if not takePlayerItem(player, item, 1) then return false end
    giveWeapon(player, 46, 1, true)
    triggerClientEvent(player, "inventory:notify", resourceRoot, "Você equipou um paraquedas.", "success")
    return true
end

-- ============================================================
-- Skate
-- ============================================================
itemsFunctions["skate"] = function(player, item)
    if isPedInVehicle(player) then
        triggerClientEvent(player, "inventory:notify", resourceRoot, "Saia do veículo para usar o skate!", "error")
        return false
    end
    if playerSkates[player] then
        triggerClientEvent(player, "inventory:notify", resourceRoot, "Você já está com seu skate colocado no chão.", "error")
        return false
    end
    if not takePlayerItem(player, item, 1) then
        return false
    end

    local px, py, pz = getElementPosition(player)
    local veh = createVehicle(509, px + 0.3, py, pz)
    local obj = createObject(14673, 0, 0, 0)

    if not isElement(veh) or not isElement(obj) then
        if isElement(veh) then destroyElement(veh) end
        if isElement(obj) then destroyElement(obj) end
        givePlayerItem(player, item, 1)
        return false
    end

    setElementDimension(veh, getElementDimension(player))
    setElementInterior(veh, getElementInterior(player))
    setElementDimension(obj, getElementDimension(player))
    setElementInterior(obj, getElementInterior(player))

    setVehiclePlateText(veh, "SKATE")
    setElementAlpha(veh, 0)
    attachElements(obj, veh, 0, -0.3, 0.1)
    warpPedIntoVehicle(player, veh, 0)

    playerSkates[player] = { vehicle = veh, object = obj }
    triggerClientEvent(player, "inventory:notify", resourceRoot, "Você subiu no skate!", "success")
    return true
end

addEventHandler("onElementClicked", root, function(button, state, player)
    if button ~= "left" or state ~= "down" or not playerSkates[player] then
        return
    end
    if source == playerSkates[player].vehicle then
        if isPedInVehicle(player) then return end
        local px, py, pz = getElementPosition(player)
        local vx, vy, vz = getElementPosition(source)
        if getDistanceBetweenPoints3D(px, py, pz, vx, vy, vz) > 4 then return end

        if isElement(playerSkates[player].object) then destroyElement(playerSkates[player].object) end
        if isElement(playerSkates[player].vehicle) then destroyElement(playerSkates[player].vehicle) end
        playerSkates[player] = nil

        givePlayerItem(player, "skate", 1)
        triggerClientEvent(player, "inventory:notify", resourceRoot, "Você guardou seu skate.", "success")
    end
end)

-- ============================================================
-- Outros Itens (Documentos, Radinho, Lockpick)
-- ============================================================
itemsFunctions["lockpick"] = function(player)
    triggerClientEvent(player, "inventory:closeForItem", resourceRoot)
    triggerEvent("bpc.lockpickBegin", player, player)
    return true
end

itemsFunctions["radinho"] = function(player)
    triggerClientEvent(player, "Radio Comunicador >> Manager render", resourceRoot)
    return true
end

local docEvents = {
    rg = "rg",
    cnh = "cnh",
    portedearmas = "porte",
    carteiraoab = "oab"
}
for docItem, docKey in pairs(docEvents) do
    itemsFunctions[docItem] = function(player)
        triggerClientEvent(player, "inventory:showDocument", resourceRoot, docKey)
        return true
    end
end

-- ============================================================
-- Execução Geral de Uso de Item
-- ============================================================
function useItem(player, itemName)
    local name = getInventoryItemName(itemName)
    if not name or not isElement(player) then
        return false
    end
    if itemsFunctions[name] then
        return itemsFunctions[name](player, name)
    else
        local cfgItem = cfg.items[name]
        if cfgItem and cfgItem.clothe then
            triggerClientEvent(player, "inventory:notify", resourceRoot, "Arraste esta roupa até o espaço correspondente no equipamento.", "info")
        else
            triggerClientEvent(player, "inventory:notify", resourceRoot, "Este item é utilizado pelo sistema correspondente.", "info")
        end
        return false
    end
end

addEvent("useInventoryItem", true)
addEventHandler("useInventoryItem", root, function(itemName)
    local player = client
    if isElement(player) then
        useItem(player, itemName)
    end
end)

-- ============================================================
-- Morte, Quit e Parada do Recurso
-- ============================================================
function inventoryHandleDeath(player)
    if not isElement(player) or not playerData[player] then return end
    local items = playerData[player].items or {}
    local remaining = {}
    local droppedCount = 0

    for _, itm in ipairs(items) do
        local cfgItem = cfg.items[itm.item]
        if cfgItem and cfgItem.loseOnDie == true then
            droppedCount = droppedCount + 1
        else
            table.insert(remaining, itm)
        end
    end

    if droppedCount > 0 then
        playerData[player].items = remaining
        savePlayerInventory(player)
        syncPlayerInventory(player)
        triggerClientEvent(player, "inventory:notify", resourceRoot, "Você perdeu seus itens ilegais ao morrer.", "error")
    end
end

addEventHandler("onPlayerWasted", root, function()
    if getElementData(source, "player.arena") then return end
    inventoryHandleDeath(source)
    unequipAllWeapons(source)
    if playerSkates[source] then
        if isElement(playerSkates[source].object) then destroyElement(playerSkates[source].object) end
        if isElement(playerSkates[source].vehicle) then destroyElement(playerSkates[source].vehicle) end
        playerSkates[source] = nil
    end
end)

addEventHandler("onPlayerQuit", root, function()
    unequipAllWeapons(source)
    if playerSkates[source] then
        if isElement(playerSkates[source].object) then destroyElement(playerSkates[source].object) end
        if isElement(playerSkates[source].vehicle) then destroyElement(playerSkates[source].vehicle) end
        playerSkates[source] = nil
    end
end)

