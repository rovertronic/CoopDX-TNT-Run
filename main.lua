-- name: \\#FF0000\\TNT Run v1.0
-- incompatible: romhack gamemode arena
-- description: An adaptation of the Minecraft minigame "TNT Run." A simple minigame where the ground collapses below you, and your goal is to be the last Mario standing.\n\nMinigame by: Rovertronic\nSpectator cam by: Blocky.cmd

-- Initialize TNT Run Minigame

local GAME_STATE_INTERMISSION = 1
local GAME_STATE_MAIN = 2
local GAME_STATE_ROUND_END = 3
local GAME_STATE_CLEAN_UP = 4

gGlobalSyncTable.timer = 100
gGlobalSyncTable.gameState = GAME_STATE_ROUND_END
gGlobalSyncTable.livingPlayers = 0
gGlobalSyncTable.totalPlayers = 0
gGlobalSyncTable.winnerStr = ""
gGlobalSyncTable.TNTdata = {}

gLocalTNTdata = {}

LEVEL_TNTRUNARENA = level_register('level_tntrunarena_entry', COURSE_NONE, 'TNT Run Arena',    'origin',    28000, 0x08, 0x08, 0x08)

local tntlist

-- TNT OBJECT

MODEL_TNT = smlua_model_util_get_id("tnt_geo")
MODEL_TNT_2 = smlua_model_util_get_id("tnt2_geo")
COL_TNT = smlua_collision_util_get("tnt_collision")

function bhv_tnt_init(obj)
    obj.oFlags = OBJ_FLAG_UPDATE_GFX_POS_AND_ANGLE
    obj.oCollisionDistance = 1000
    obj.collisionData = COL_TNT
    obj.oFaceAngleYaw = 0;
    obj.oFaceAngleRoll = 0;
    obj.oFaceAnglePitch = 0;
    --network_init_object(obj, false, {"oAction","activeFlags"})
end

function bhv_tnt_loop(obj)
    local myNetworkIndex = obj.oUnk1A8

    if gGlobalSyncTable.gameState == GAME_STATE_MAIN then
        -- During Game
        if (obj.oAction == 0) then
            obj.oOpacity = 100
            if (gGlobalSyncTable.TNTdata[myNetworkIndex] == nil) then
                -- Other player stepped on it
                obj.oAction = 1
                obj.oTimer = 0
            end
            if (gMarioStates[0].marioObj.platform == obj) then
                -- I stepped on it
                gGlobalSyncTable.TNTdata[myNetworkIndex] = nil
                obj.oAction = 1
                obj.oTimer = 0
            end 
        end
        if (obj.oAction == 1) then
            obj.oOpacity = 78 - obj.oTimer
            if (obj.oTimer > 20) then
                obj_mark_for_deletion(obj)
                gLocalTNTdata[myNetworkIndex] = nil
            end
        end
    else
        -- Idle
        obj.oOpacity = 100
    end
    load_object_collision_model()
end

id_bhvTnt = hook_behavior(nil, OBJ_LIST_SURFACE, true, bhv_tnt_init, bhv_tnt_loop)

-- GAME CONTROL

function reset_local_tnt_data()
    tntlist = {}
    local index = 1
    for x = 0, 15 do
        for z = 0, 15 do
            for layer = 0, 2 do
                gLocalTNTdata[index] = nil
                index = index + 1
            end
        end
    end
end

reset_local_tnt_data()

function spawn_arena_tnt_network()
    tntlist = {}
    local index = 1
    for x = 0, 15 do
        for z = 0, 15 do
            for layer = 0, 2 do
                gGlobalSyncTable.TNTdata[index] = 1
                index = index + 1
            end
        end
    end
end

function spawn_arena_tnt()
    tntlist = {}
    local index = 1

    for x = 0, 15 do
        for z = 0, 15 do
            for layer = 0, 2 do

                if gLocalTNTdata[index] == nil and gGlobalSyncTable.TNTdata[index] == 1 then
                    local model_id = MODEL_TNT
                    if math.random(0,3) == 3 then
                        model_id = MODEL_TNT_2
                    end
                    local obj = spawn_non_sync_object(
                        id_bhvTnt,
                        model_id,
                        200*x, 400+1500*layer, 200*z,
                        nil)
                    if (obj) then
                        obj.oUnk1A8 = index
                        gLocalTNTdata[index] = obj
                    end
                end

                index = index + 1
            end
        end
    end
end

function clean_up_tnt()
    if tntlist == nil then return end
    for i, v in pairs (tntlist) do
        obj_mark_for_deletion(v)
        network_send_object(v,true)
    end
    tntlist = nil
end

function mario_update_local(m)
    m.health = 0x800
    if (m.pos.y < 3000 and gGlobalSyncTable.gameState == GAME_STATE_INTERMISSION) then
        -- Teleport to top at start of game
        m.pos.x = math.random(200*15)
        m.pos.z = math.random(200*15)
        m.pos.y = 4500
        gLakituState.pos.y = 4600
        gLakituState.curPos.y = 4600
        gLakituState.goalPos.y = 4600
        m.action = ACT_IDLE
        m.marioObj.header.gfx.node.flags = m.marioObj.header.gfx.node.flags | GRAPH_RENDER_ACTIVE;
    end
    if (m.controller.buttonPressed & U_JPAD) ~= 0 then
    end
    if m.pos.y < 200 and gPlayerSyncTable[0].alive then
        gPlayerSyncTable[0].alive = false
        --gPlayerSyncTable[0].team = TEAM_SPECTATOR
        djui_chat_message_create("You died.")
    end
    if not gPlayerSyncTable[0].alive then
        m.action = ACT_DISAPPEARED
    end
end

function level_check()
    local np = gNetworkPlayers[0]
    if np.currLevelNum ~= LEVEL_TNTRUNARENA then
        warp_to_level(LEVEL_TNTRUNARENA, 1, 1)
        return false
    end
    return true
end

function mario_update(m)
    if m.playerIndex == 0 then
        level_check()

        mario_update_local(m)
        m.peakHeight = m.pos.y

        local np = gNetworkPlayers[0]
        if not obj_get_nearest_object_with_behavior_id(m.marioObj,id_bhvTnt) then
            reset_local_tnt_data()
        end
        spawn_arena_tnt()
    end
end

function tnt_run_game_loop()
    if not network_is_server() then return end

    gGlobalSyncTable.timer = gGlobalSyncTable.timer - 1

    if gGlobalSyncTable.gameState == GAME_STATE_INTERMISSION then
        if gGlobalSyncTable.timer < 0 then
            gGlobalSyncTable.gameState = GAME_STATE_MAIN
        end
    else if gGlobalSyncTable.gameState == GAME_STATE_MAIN then
            
            local alivecount = 0
            local lastname = "Nobody"
            for i = 0, (MAX_PLAYERS - 1) do
                local m  = gMarioStates[i]
                local s  = gPlayerSyncTable[i]
                local np = gNetworkPlayers[i]
                if np.connected and s.alive then
                    lastname = np.name
                    alivecount = alivecount + 1
                end
            end
            gGlobalSyncTable.livingPlayers = alivecount

            local endgamecount = 1
            if (gGlobalSyncTable.totalPlayers == 1) then
                endgamecount = 0
            end
            if (alivecount <= endgamecount) then
                gGlobalSyncTable.gameState = GAME_STATE_ROUND_END
                gGlobalSyncTable.timer = 100
                gGlobalSyncTable.winnerStr = lastname
            end

        else if gGlobalSyncTable.gameState == GAME_STATE_ROUND_END then
                if gGlobalSyncTable.timer <= 0 then
                    gGlobalSyncTable.timer = 200
                    gGlobalSyncTable.gameState = GAME_STATE_INTERMISSION
                    spawn_arena_tnt_network()

                    --Set all players to alive
                    local playerct = 0
                    for i = 0, (MAX_PLAYERS - 1) do
                        local m  = gMarioStates[i]
                        local s  = gPlayerSyncTable[i]
                        local np = gNetworkPlayers[i]
                        if np.connected then
                            s.alive = true
                            playerct = playerct + 1
                        end
                    end
                    gGlobalSyncTable.livingPlayers = playerct
                    gGlobalSyncTable.totalPlayers = gGlobalSyncTable.livingPlayers
                end
            end
        end
    end
    
end

function hex_to_rgb(hex)
    -- remove the # and the \\ from the hex so that we can convert it properly
    hex = hex:gsub('#','')
    hex = hex:gsub('\\','')

    if hex_valid(hex) then
        return tonumber('0x'..hex:sub(1,2)), tonumber('0x'..hex:sub(3,4)), tonumber('0x'..hex:sub(5,6))
    else
        return 0, 0, 0
    end
end

function djui_hud_print_colored_text(text, x, y, scale)
    -- just incase silly me does something stupid
    text = tostring(text)
    local inSlash = false
    local hex = ""

    -- loop thru each character in the string and render that char
    for i = 1, #text do
        -- get character
        local c = text:sub(i,i)
        -- if character is a backslash, then switch inslash
        if c == "\\" then
            -- we are now in (or out) of the slash, set variable accordingly
            inSlash = not inSlash
            -- reset hex if needed
            if inSlash then
                hex = ""
            end
        elseif inSlash then
            -- set hex var
            hex = hex .. c
        elseif not inSlash then
            if hex:len() == 7 then
                -- get rgb
                local r, g, b = hex_to_rgb(hex)
                -- set color to rgb
                djui_hud_set_color(r, g, b, djui_hud_get_color().a)
            end
            -- print character
            djui_hud_print_text(c, x, y, scale)
            -- increase position
            x = x + (djui_hud_measure_text(c) * scale)
        end
    end
end


function tnt_run_hud()
    djui_hud_set_color(0, 0, 0, 128)
    djui_hud_render_rect(10, 10, 700, 62)

    local timerstr = tostring(math.floor(gGlobalSyncTable.timer/30))
    local playerstr = tostring(gGlobalSyncTable.livingPlayers) .. "/" .. tostring(gGlobalSyncTable.totalPlayers)

    local str = "Game starts in... " ..timerstr
    if gGlobalSyncTable.gameState == GAME_STATE_MAIN then
        str = "Players Remaining: " ..playerstr
    end
    if gGlobalSyncTable.gameState == GAME_STATE_ROUND_END then
        str = "Winner: " .. gGlobalSyncTable.winnerStr
    end

    djui_hud_set_color(255, 255, 255, 255)
    djui_hud_print_colored_text(str,10,13,2)
end

function tnt_run_client_init()
    gPlayerSyncTable[0].alive = false
end

hud_hide()

hook_event(HOOK_MARIO_UPDATE, mario_update)
hook_event(HOOK_ON_HUD_RENDER, tnt_run_hud)
hook_event(HOOK_UPDATE, tnt_run_game_loop)
hook_event(HOOK_ON_LEVEL_INIT, tnt_run_client_init)