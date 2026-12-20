playerData = {}

-- ============================================================
-- Utilitários do Servidor
-- ============================================================
function getPlayerByServerId(id)
    if not id then return false end
    local numId = tonumber(id)
    for _, p in ipairs(getElementsByType("player")) do
        if getElementData(p, "ID") == numId or getElementData(p, "id") == numId then
            return p
        end
    end
    -- Fallback: procura por nome parcial
    for _, p in ipairs(getElementsByType("player")) do
        if string.find(string.lower(getPlayerName(p)), string.lower(tostring(id)), 1, true) then
            return p
        end
    end
    return false
end

function calculateInventoryUsage(items)
    local totalWeight = 0
    for _, itm in ipairs(items or {}) do
        local cfgItem = cfg.items[itm.item]
        local weight = cfgItem and tonumber(cfgItem.weight) or 0.1
        totalWeight = totalWeight + (weight * (tonumber(itm.qtd) or 0))
    end
    return math.floor(totalWeight * 100 + 0.5) / 100
end

function getFirstFreeSlot(items, maxSlots)
    local occupied = {}
    for _, itm in ipairs(items or {}) do
        if itm.slot then
            occupied[tonumber(itm.slot)] = true
        end
    end
    for slot = 1, maxSlots do
        if not occupied[slot] then
            return slot
        end
    end
    return false
end

-- ============================================================
-- Sincronização do Inventário com o Cliente
-- ============================================================
function syncPlayerInventory(player)
    if not isElement(player) or not playerData[player] then
        return
    end
    playerData[player].usage = calculateInventoryUsage(playerData[player].items)
    triggerClientEvent(player, "updateInventoryItems", resourceRoot, playerData[player])
end

function savePlayerInventory(player)
    if not isElement(player) or not playerData[player] then
        return false
    end
    local acc = getPlayerAccount(player)
    if not acc or isGuestAccount(acc) then
        return false
    end
    local accName = getAccountName(acc)
    return dbSavePlayer(accName, playerData[player].items, playerData[player].slots, playerData[player].max_weight, playerData[player].quick_access, playerData[player].clothes)
end

function loadPlayerInventory(player, dontSync)
    if not isElement(player) then return false end
    local acc = getPlayerAccount(player)
    local accName = (acc and not isGuestAccount(acc)) and getAccountName(acc) or ("guest_" .. getPlayerName(player))
    local saved = (acc and not isGuestAccount(acc)) and dbLoadPlayer(accName) or nil
    if saved then
        playerData[player] = saved
        playerData[player].usage = calculateInventoryUsage(saved.items)
    else
        -- Valores padrão para nova conta
        playerData[player] = {
            account = accName,
            items = {},
            slots = cfg.slots and cfg.slots['Everyone'] or 20,
            max_weight = cfg.maxWeight and cfg.maxWeight['Pequena'] or 30,
            usage = 0,
            quick_access = {},
            clothes = {}
        }
    end
    if not dontSync then
        syncPlayerInventory(player)
    end
    return true
end

-- ============================================================
-- Funções de Gerenciamento de Itens (API / Exports)
-- ============================================================
function getPlayerItems(player)
    if not isElement(player) or not playerData[player] then
        return {}
    end
    return playerData[player].items or {}
end

function getPlayerData(player)
    if not isElement(player) or not playerData[player] then
        return nil
    end
    return playerData[player]
end

function getPlayerItemQuantity(player, itemName)
    local name = getInventoryItemName(itemName)
    if not name or not isElement(player) or not playerData[player] then
        return 0
    end
    local count = 0
    for _, itm in ipairs(playerData[player].items or {}) do
        if itm.item == name then
            count = count + (tonumber(itm.qtd) or 0)
        end
    end
    return count
end

function hasPlayerItem(player, itemName, qtd)
    local current = getPlayerItemQuantity(player, itemName)
    return current >= (tonumber(qtd) or 1)
end

function getPlayerInventoryWeight(player)
    if not isElement(player) or not playerData[player] then
        return 0
    end
    return calculateInventoryUsage(playerData[player].items)
end

function setPlayerInventoryWeight(player, maxWeight)
    if not isElement(player) or not playerData[player] then
        return false
    end
    local w = tonumber(maxWeight)
    if not w or w <= 0 then return false end
    playerData[player].max_weight = w
    savePlayerInventory(player)
    syncPlayerInventory(player)
    return true
end

function givePlayerItem(player, itemName, qtd, slotTarget)
    local name = getInventoryItemName(itemName)
    if not name or not isElement(player) or not playerData[player] then
        return false, "Item ou jogador inválido."
    end
    local quantity = math.floor(tonumber(qtd) or 1)
    if quantity <= 0 then
        return false, "Quantidade inválida."
    end

    local cfgItem = cfg.items[name]
    if not cfgItem then
        return false, "Item não cadastrado na configuração."
    end

    local itemWeight = (tonumber(cfgItem.weight) or 0.1) * quantity
    local currentUsage = calculateInventoryUsage(playerData[player].items)
    local maxWeight = tonumber(playerData[player].max_weight) or 30

    if (currentUsage + itemWeight) > maxWeight then
        return false, "Mochila cheia! Peso excedido."
    end

    local items = playerData[player].items
    local existingEntry = nil
    for _, itm in ipairs(items) do
        if itm.item == name then
            existingEntry = itm
            break
        end
    end

    if existingEntry then
        existingEntry.qtd = existingEntry.qtd + quantity
    else
        local freeSlot = slotTarget or getFirstFreeSlot(items, playerData[player].slots or 20)
        if not freeSlot or freeSlot > (playerData[player].slots or 20) then
            return false, "Sem espaços livres na mochila."
        end
        table.insert(items, {
            item = name,
            qtd = quantity,
            slot = freeSlot,
            image = name .. ".png"
        })
    end

    savePlayerInventory(player)
    syncPlayerInventory(player)
    return true
end

function takePlayerItem(player, itemName, qtd)
    local name = getInventoryItemName(itemName)
    if not name or not isElement(player) or not playerData[player] then
        return false, "Item ou jogador inválido."
    end
    local quantity = math.floor(tonumber(qtd) or 1)
    if quantity <= 0 then
        return false, "Quantidade inválida."
    end

    local items = playerData[player].items
    local foundIdx = nil
    local currentQtd = 0
    for idx, itm in ipairs(items) do
        if itm.item == name then
            foundIdx = idx
            currentQtd = itm.qtd
            break
        end
    end

    if not foundIdx or currentQtd < quantity then
        return false, "Quantidade insuficiente do item."
    end

    if currentQtd == quantity then
        table.remove(items, foundIdx)
    else
        items[foundIdx].qtd = currentQtd - quantity
    end

    savePlayerInventory(player)
    syncPlayerInventory(player)
    return true
end

function clearPlayerInventory(player)
    if not isElement(player) or not playerData[player] then
        return false
    end
    playerData[player].items = {}
    playerData[player].quick_access = {}
    savePlayerInventory(player)
    syncPlayerInventory(player)
    return true
end

-- ============================================================
-- Manipuladores de Eventos do Cliente
-- ============================================================
addEvent("inventory:requestItems", true)
addEventHandler("inventory:requestItems", root, function()
    local player = client or source
    if isElement(player) and getElementType(player) == "player" then
        if not playerData[player] then
            loadPlayerInventory(player)
        else
            syncPlayerInventory(player)
        end
    end
end)

addEvent("inventory:requestAppearance", true)
addEventHandler("inventory:requestAppearance", root, function()
    local player = client or source
    if isElement(player) then
        local gender = getElementData(player, "gender") or "male"
        local clothes = {}
        if exports.bpc_custom and exports.bpc_custom.getPlayerAppearance then
            local app = exports.bpc_custom:getPlayerAppearance(player)
            if app and type(app.clothes) == "table" then
                clothes = app.clothes
            end
        end
        if next(clothes) == nil and playerData[player] and playerData[player].clothes then
            clothes = playerData[player].clothes
        end
        if playerData[player] then
            playerData[player].clothes = clothes
        end
        local appPayload = {
            clothes = clothes,
            gender = gender
        }
        triggerClientEvent(player, "updatePlayerAppearance", resourceRoot, appPayload)
        triggerClientEvent(player, "inventory:syncAppearance", resourceRoot, clothes)
    end
end)

addEvent("updateSlotItems", true)
addEventHandler("updateSlotItems", root, function(sourceSlot, targetSlot)
    local player = client or source
    if not isElement(player) or not playerData[player] then return end

    if type(sourceSlot) == "table" then
        local maxSlots = playerData[player].slots or 20
        local updatedSlots = {}
        for _, itm in ipairs(sourceSlot) do
            if itm.item and itm.slot and tonumber(itm.slot) and tonumber(itm.slot) >= 1 and tonumber(itm.slot) <= maxSlots then
                updatedSlots[itm.item] = tonumber(itm.slot)
            end
        end
        for _, currentItm in ipairs(playerData[player].items) do
            if updatedSlots[currentItm.item] then
                currentItm.slot = updatedSlots[currentItm.item]
            end
        end
        savePlayerInventory(player)
        return
    end

    local src = tonumber(sourceSlot)
    local tgt = tonumber(targetSlot)
    if not src or not tgt or src == tgt then return end
    if tgt < 1 or tgt > (playerData[player].slots or 20) then return end

    local items = playerData[player].items
    local srcEntry, srcIdx = nil, nil
    local tgtEntry, tgtIdx = nil, nil

    for idx, itm in ipairs(items) do
        if itm.slot == src then
            srcEntry = itm
            srcIdx = idx
        elseif itm.slot == tgt then
            tgtEntry = itm
            tgtIdx = idx
        end
    end

    if not srcEntry then return end

    if tgtEntry then
        -- Se for o mesmo item, combina as quantidades
        if srcEntry.item == tgtEntry.item then
            tgtEntry.qtd = tgtEntry.qtd + srcEntry.qtd
            table.remove(items, srcIdx)
        else
            -- Troca de posições (swap)
            srcEntry.slot = tgt
            tgtEntry.slot = src
        end
    else
        srcEntry.slot = tgt
    end

    savePlayerInventory(player)
    syncPlayerInventory(player)
end)

addEvent("inventory:setQuickAccess", true)
addEventHandler("inventory:setQuickAccess", root, function(quickSlot, itemName)
    local player = client
    if not isElement(player) or not playerData[player] then return end
    local qSlot = tonumber(quickSlot)
    if not qSlot or qSlot < 1 or qSlot > 5 then return end

    playerData[player].quick_access = playerData[player].quick_access or {}
    if itemName and itemName ~= "" then
        playerData[player].quick_access[qSlot] = itemName
    else
        playerData[player].quick_access[qSlot] = nil
    end

    savePlayerInventory(player)
    syncPlayerInventory(player)
end)

addEvent("inventory:sendItem", true)
addEventHandler("inventory:sendItem", root, function(targetPlayerId, itemName, quantity)
    local player = client
    if not isElement(player) or not playerData[player] then return end

    local targetPlayer = getPlayerByServerId(targetPlayerId)
    if not isElement(targetPlayer) or targetPlayer == player then
        triggerClientEvent(player, "inventory:notify", resourceRoot, "Jogador não encontrado ou inválido.", "error")
        return
    end

    local px, py, pz = getElementPosition(player)
    local tx, ty, tz = getElementPosition(targetPlayer)
    if getDistanceBetweenPoints3D(px, py, pz, tx, ty, tz) > 4 then
        triggerClientEvent(player, "inventory:notify", resourceRoot, "O jogador está muito longe de você.", "error")
        return
    end

    local name = getInventoryItemName(itemName)
    local qtd = math.floor(tonumber(quantity) or 1)
    if not name or qtd <= 0 then
        triggerClientEvent(player, "inventory:notify", resourceRoot, "Item ou quantidade inválida.", "error")
        return
    end

    local cfgItem = cfg.items[name]
    if cfgItem and cfgItem.tradable == false then
        triggerClientEvent(player, "inventory:notify", resourceRoot, "Este item não pode ser enviado.", "error")
        return
    end

    if not hasPlayerItem(player, name, qtd) then
        triggerClientEvent(player, "inventory:notify", resourceRoot, "Você não possui essa quantidade do item.", "error")
        return
    end

    local success, err = givePlayerItem(targetPlayer, name, qtd)
    if not success then
        triggerClientEvent(player, "inventory:notify", resourceRoot, "O outro jogador não pôde receber o item: " .. tostring(err), "error")
        return
    end

    takePlayerItem(player, name, qtd)
    setPedAnimation(player, "DEALER", "DEALER_DEAL", 2000, false, false, false, false)
    setPedAnimation(targetPlayer, "DEALER", "DEALER_DEAL", 2000, false, false, false, false)

    triggerClientEvent(player, "inventory:notify", resourceRoot, "Você enviou " .. qtd .. "x " .. (cfgItem and cfgItem.name or name) .. " para " .. getPlayerName(targetPlayer) .. ".", "success")
    triggerClientEvent(targetPlayer, "inventory:notify", resourceRoot, "Você recebeu " .. qtd .. "x " .. (cfgItem and cfgItem.name or name) .. " de " .. getPlayerName(player) .. ".", "success")
end)

local playerToggledClothes = {}

addEventHandler("onPlayerQuit", root, function()
    playerToggledClothes[source] = nil
end)

addEvent("inventory:toggleClothe", true)
addEventHandler("inventory:toggleClothe", root, function(categoryOrItem, texture, model)
    local player = client or source
    if not isElement(player) or not playerData[player] then return end
    playerData[player].clothes = playerData[player].clothes or {}
    local gender = getElementData(player, "gender") or "male"
    playerToggledClothes[player] = playerToggledClothes[player] or {}

    -- Obter a aparência mais recente de bpc_custom
    local customApp = nil
    if exports.bpc_custom and exports.bpc_custom.getPlayerAppearance then
        customApp = exports.bpc_custom:getPlayerAppearance(player)
    end
    if not customApp or type(customApp) ~= "table" then
        customApp = {
            clothes = playerData[player].clothes or {},
            gender = gender
        }
    end
    customApp.clothes = customApp.clothes or {}

    if texture and texture ~= "" then
        if model and tonumber(model) and tonumber(model) > 0 then
            customApp.clothes[texture] = tonumber(model)
            playerData[player].clothes[texture] = tonumber(model)
        else
            customApp.clothes[texture] = nil
            playerData[player].clothes[texture] = nil
        end
    elseif categoryOrItem then
        local itmName = getInventoryItemName(categoryOrItem)
        if itmName and cfg.items[itmName] and cfg.items[itmName].clothe then
            local conf = cfg.items[itmName]
            local spec = conf.clothe[gender] or conf.clothe.male or conf.clothe.female or conf.clothe
            if spec and spec.texture then
                if customApp.clothes[spec.texture] or playerData[player].clothes[spec.texture] then
                    customApp.clothes[spec.texture] = nil
                    playerData[player].clothes[spec.texture] = nil
                    givePlayerItem(player, itmName, 1)
                else
                    if hasPlayerItem(player, itmName, 1) then
                        local cat = conf.clothe.type
                        if cat == "Shorts" then cat = "Calças" end
                        local catList = cfg.clothes and cfg.clothes[gender] and cfg.clothes[gender][cat]
                        if catList then
                            for _, cdef in ipairs(catList) do
                                local t = cdef[1] or cdef.texture
                                if t then
                                    customApp.clothes[t] = nil
                                    playerData[player].clothes[t] = nil
                                end
                            end
                        end
                        for itm2, conf2 in pairs(cfg.items) do
                            if conf2.clothe then
                                local cType2 = conf2.clothe.type
                                if cType2 == "Shorts" then cType2 = "Calças" end
                                if cType2 == cat then
                                    local sp2 = conf2.clothe[gender] or conf2.clothe.male or conf2.clothe.female or conf2.clothe
                                    if sp2 and sp2.texture and (customApp.clothes[sp2.texture] or playerData[player].clothes[sp2.texture]) then
                                        customApp.clothes[sp2.texture] = nil
                                        playerData[player].clothes[sp2.texture] = nil
                                        givePlayerItem(player, itm2, 1)
                                    end
                                end
                            end
                        end

                        takePlayerItem(player, itmName, 1)
                        customApp.clothes[spec.texture] = tonumber(spec.model) or 1
                        playerData[player].clothes[spec.texture] = tonumber(spec.model) or 1
                    end
                end
            end
        else
            -- Clique no ícone de categoria de equipamento (ex: "Blusas", "Calças", "Sapatos", etc.)
            local category = categoryOrItem
            local catList = cfg.clothes and cfg.clothes[gender] and cfg.clothes[gender][category]

            -- 1. Verificar se o jogador está vestindo alguma peça dessa categoria
            local wornTex = nil
            local wornModel = nil
            local wornItem = nil

            if catList then
                for _, clotheDef in ipairs(catList) do
                    local tex = clotheDef[1] or clotheDef.texture
                    local val = customApp.clothes[tex] or playerData[player].clothes[tex]
                    if tex and val and tonumber(val) and tonumber(val) > 0 then
                        wornTex = tex
                        wornModel = tonumber(val)
                        break
                    end
                end
            end

            -- Verificar se é item de inventário vestido
            if not wornTex then
                for itm, conf in pairs(cfg.items) do
                    if conf.clothe then
                        local cType = conf.clothe.type
                        if cType == "Shorts" then cType = "Calças" end
                        if cType == category then
                            local sp = conf.clothe[gender] or conf.clothe.male or conf.clothe.female or conf.clothe
                            if sp and sp.texture then
                                local val = customApp.clothes[sp.texture] or playerData[player].clothes[sp.texture]
                                if val and tonumber(val) and tonumber(val) > 0 then
                                    wornTex = sp.texture
                                    wornModel = tonumber(val)
                                    wornItem = itm
                                    break
                                end
                            end
                        end
                    end
                end
            end

            if wornTex then
                -- ESTÁ VESTIDO -> REMOVER / DESEQUIPAR
                if wornItem then
                    customApp.clothes[wornTex] = nil
                    playerData[player].clothes[wornTex] = nil
                    givePlayerItem(player, wornItem, 1)
                else
                    -- Salvar na memória temporária para poder reequipar ao clicar novamente
                    playerToggledClothes[player][category] = { texture = wornTex, model = wornModel }
                    customApp.clothes[wornTex] = nil
                    playerData[player].clothes[wornTex] = nil
                end
            else
                -- NÃO ESTÁ VESTIDO -> REEQUIPAR
                local saved = playerToggledClothes[player][category]
                if saved and saved.texture and saved.model then
                    customApp.clothes[saved.texture] = saved.model
                    playerData[player].clothes[saved.texture] = saved.model
                    playerToggledClothes[player][category] = nil
                else
                    -- Se não tinha peça salva, verificar se tem algum item no inventário
                    for itm, conf in pairs(cfg.items) do
                        if conf.clothe then
                            local cType = conf.clothe.type
                            if cType == "Shorts" then cType = "Calças" end
                            if cType == category then
                                if hasPlayerItem(player, itm, 1) then
                                    local sp = conf.clothe[gender] or conf.clothe.male or conf.clothe.female or conf.clothe
                                    if sp and sp.texture then
                                        takePlayerItem(player, itm, 1)
                                        customApp.clothes[sp.texture] = tonumber(sp.model) or 1
                                        playerData[player].clothes[sp.texture] = tonumber(sp.model) or 1
                                        break
                                    end
                                end
                            end
                        end
                    end
                end
            end
        end
    end

    -- Sincronizar com bpc_custom para atualizar o personagem no mundo 3D
    if exports.bpc_custom and exports.bpc_custom.savePlayerAppearance then
        exports.bpc_custom:savePlayerAppearance(player, customApp)
    end

    playerData[player].clothes = customApp.clothes
    savePlayerInventory(player)
    syncPlayerInventory(player)

    local appPayload = {
        clothes = customApp.clothes or {},
        gender = gender
    }
    triggerClientEvent(player, "updatePlayerAppearance", resourceRoot, appPayload)
    triggerClientEvent(player, "inventory:syncAppearance", resourceRoot, customApp.clothes or {})
end)

-- ============================================================
-- Ciclo de Vida e Comandos
-- ============================================================
addEventHandler("onPlayerLogin", root, function(_, currAcc)
    loadPlayerInventory(source)
    bindKey(source, (cfg and cfg.key) or "B", "down", "mochila")
end)

addEventHandler("onPlayerQuit", root, function()
    savePlayerInventory(source)
    playerData[source] = nil
end)

addEventHandler("onResourceStart", resourceRoot, function()
    local invKey = (cfg and cfg.key) or "B"
    for _, p in ipairs(getElementsByType("player")) do
        loadPlayerInventory(p, true)
        bindKey(p, invKey, "down", "mochila")
    end
end)

addEventHandler("onResourceStop", resourceRoot, function()
    for _, p in ipairs(getElementsByType("player")) do
        savePlayerInventory(p)
    end
end)

function cmdMochila(player)
    if not isElement(player) then return end
    local pData = playerData[player] or { items = {}, slots = 20, max_weight = 30 }
    triggerClientEvent(player, "manageInventory", resourceRoot, pData)
end
addCommandHandler("mochila", cmdMochila)
addCommandHandler("inv", cmdMochila)

function cmdDarItem(player, _, targetId, itemName, qtd)
    if isElement(player) and not hasObjectPermissionTo(player, "command.kick", false) then
        outputChatBox("Você não possui permissão para usar este comando.", player, 255, 100, 100)
        return
    end
    if not targetId or not itemName then
        local msg = "Uso: /daritem [id/nick] [nome_item] [quantidade]"
        if isElement(player) then outputChatBox(msg, player, 255, 200, 100) else outputServerLog(msg) end
        return
    end
    local target = getPlayerByServerId(targetId)
    if not isElement(target) then
        local msg = "Jogador não encontrado."
        if isElement(player) then outputChatBox(msg, player, 255, 100, 100) else outputServerLog(msg) end
        return
    end
    local amount = tonumber(qtd) or 1
    local success, err = givePlayerItem(target, itemName, amount)
    local resultMsg = success and ("Item " .. itemName .. " (" .. amount .. "x) entregue para " .. getPlayerName(target) .. ".") or ("Erro ao dar item: " .. tostring(err))
    if isElement(player) then
        outputChatBox(resultMsg, player, success and 100 or 255, success and 255 or 100, 100)
    else
        outputServerLog(resultMsg)
    end
end
addCommandHandler("daritem", cmdDarItem)

function cmdTirarItem(player, _, targetId, itemName, qtd)
    if isElement(player) and not hasObjectPermissionTo(player, "command.kick", false) then
        outputChatBox("Você não possui permissão para usar este comando.", player, 255, 100, 100)
        return
    end
    if not targetId or not itemName then
        local msg = "Uso: /tiraritem [id/nick] [nome_item] [quantidade]"
        if isElement(player) then outputChatBox(msg, player, 255, 200, 100) else outputServerLog(msg) end
        return
    end
    local target = getPlayerByServerId(targetId)
    if not isElement(target) then
        local msg = "Jogador não encontrado."
        if isElement(player) then outputChatBox(msg, player, 255, 100, 100) else outputServerLog(msg) end
        return
    end
    local amount = tonumber(qtd) or 1
    local success, err = takePlayerItem(target, itemName, amount)
    local resultMsg = success and ("Removido " .. amount .. "x de " .. itemName .. " de " .. getPlayerName(target) .. ".") or ("Erro ao tirar item: " .. tostring(err))
    if isElement(player) then
        outputChatBox(resultMsg, player, success and 100 or 255, success and 255 or 100, 100)
    else
        outputServerLog(resultMsg)
    end
end
addCommandHandler("tiraritem", cmdTirarItem)

function cmdLimparInv(player, _, targetId)
    if isElement(player) and not hasObjectPermissionTo(player, "command.kick", false) then
        outputChatBox("Você não possui permissão para usar este comando.", player, 255, 100, 100)
        return
    end
    local target = targetId and getPlayerByServerId(targetId) or player
    if not isElement(target) then
        outputChatBox("Jogador não encontrado.", player, 255, 100, 100)
        return
    end
    clearPlayerInventory(target)
    outputChatBox("Inventário de " .. getPlayerName(target) .. " foi limpo.", player, 100, 255, 100)
end
addCommandHandler("limparinv", cmdLimparInv)

