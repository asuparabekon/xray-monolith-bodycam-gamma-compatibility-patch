-- Run with the engine's live harness on fake_start.
local weapon = 'wpn_grot_tan_cortex'
local pistol = 'wpn_usp'
local hk = 'wpn_hk416d'
local silencer = 'wpn_sil_surfire'
ab.loadout({weapon, pistol, hk, silencer})
local distances, fired = {}, 0
local created = {}
local function count_particle(name)
    created[name] = (created[name] or 0) + 1
    return particles_object(name)
end
local function sample(_, gun)
    if gun:section() == weapon then fired = fired + 1 end
end
local function track()
    local gun = db.actor:active_item()
    if not gun or gun:section() ~= weapon then return end
    local casing, bolt = gun:bone_id('casing', true), gun:bone_id('bolt', true)
    assert(casing ~= 65535 and bolt ~= 65535, 'missing Grot HUD bones')
    if gun:bone_visible(casing, true) then
        distances[#distances + 1] = gun:bone_position(casing, true):distance_to(gun:bone_position(bolt, true))
    end
end
local function check()
    local low, high, in_range = math.huge, 0, false
    for _, distance in ipairs(distances) do
        low, high = math.min(low, distance), math.max(high, distance)
        if distance > .06 and distance < .6 then in_range = true end
    end
    bodycam_gun_smoke.particles_object = nil
    local muzzle = created['bodycam\\muzzle_puff'] or 0
    local wisps = created['bodycam\\port_wisp'] or 0
    live.log('[GROT-SMOKE] shots=%d muzzle=%d brass=%d visible_samples=%d range=%.3f..%.3f',
        fired, muzzle, wisps, #distances, low, high)
    -- The Grot has no HUD casing point, only animated brass: one wisp per shot at most, as the case clears.
    assert(muzzle == fired and wisps > 0 and wisps <= fired, 'expected muzzle and moving brass emissions')
    assert(fired > 0 and high - low > .02 and in_range, 'no moving casing sampled after firing')
    UnregisterScriptCallback('actor_on_weapon_fired', sample)
    UnregisterScriptCallback('actor_on_update', track)
end
local function hk_case(suppressed)
    local start
    return {name=suppressed and 'hk_suppressed' or 'hk_open', weapon=hk, mode=0, wait=2, duration=4,
        steps={{.2,function()
            local gun = db.actor:active_item()
            if suppressed then gun:weapon_addon_attach(assert(db.actor:object(silencer))) end
        end},{.8,function()
            local gun = db.actor:active_item()
            assert(gun:cast_Weapon():IsSilencerAttached() == suppressed, 'HK suppressor state')
            start = gun:get_ammo_in_magazine()
            created = {}
            bodycam_gun_smoke.particles_object = count_particle
        end},{3.7,function()
            bodycam_gun_smoke.particles_object = nil
            local shots = start - db.actor:active_item():get_ammo_in_magazine()
            local normal = created['bodycam\\muzzle_puff'] or 0
            local quiet = created['bodycam\\muzzle_puff_suppressed'] or 0
            local port = created['bodycam\\port_wisp'] or 0
            live.log('[HK-SMOKE] suppressed=%s shots=%d normal=%d subdued=%d port=%d', tostring(suppressed), shots, normal, quiet, port)
            assert(shots>0 and normal==(suppressed and 0 or shots) and quiet==(suppressed and shots or 0))
            assert(port > 0 and port <= 2 * shots, 'expected ejection-port smoke from the casing point')
        end}}, holds={{'kWPN_FIRE',1.4,1.88}}, shots={{1.75,'burst'}}}
end
-- The short-range lamp lights the smoke against a distant background.
-- Running this case without gunfire isolates the smoke from muzzle flash.
local probe = {name='lighting', weapon=hk, mode=0, wait=2, duration=8,
    steps={{.1,function(c)
        db.actor:set_actor_direction(.65, .35)
        c.puffs = {}
        c.light = script_light()
        c.light.type = 1
        c.light.range = 2
        c.light.shadow = false
        c.light.volumetric = false
    end},{2.5,function(c)
        c.light.color = fcolor():set(1, .04, .02, 1)
        c.light.enabled = true
    end},{5,function(c)
        c.light.color = fcolor():set(.02, .10, 1, 1)
    end},{7.8,function(c)
        c.light.enabled = false
        c.light:update()
    end}},
    tick=function(c, t)
        if not c.light or t >= 7.8 then return end
        local d = device()
        local origin = vector():set(d.cam_pos):mad(d.cam_dir, .72)
        origin.y = origin.y + .16
        c.light:set_position(origin)
        c.light:update()
        if not c.last or t - c.last > .16 then
            local fx = particles_object('bodycam\\muzzle_puff')
            fx:set_direction(d.cam_dir)
            fx:play_at_pos(origin, true)
            c.puffs[#c.puffs+1] = fx
            c.last = t
        end
    end,
    shots={{1.8,'ambient'},{4.25,'red'},{6.8,'blue'}}}
ab.run({name='gun_smoke', stationary=true, diagnostics=0, cases={{
    name='shared_preset_usp', weapon=pistol, mode=0, wait=3, duration=4,
    steps={{.3, function()
        created = {}
        local preset = ini_sys:r_string_ex(pistol, 'flame_particles')
        live.log('[SHARED-SMOKE] weapon=%s preset=%s', pistol, tostring(preset))
        assert(preset == 'weapons\\generic_weapon03')
        bodycam_gun_smoke.particles_object = count_particle
    end}, {3.8, function()
        bodycam_gun_smoke.particles_object = nil
        local count = created['bodycam\\muzzle_puff'] or 0
        live.log('[SHARED-SMOKE] weapon=%s muzzle=%d port=%d', pistol,count,created['bodycam\\port_wisp'] or 0)
        assert(count > 0, 'shared muzzle preset did not emit')
    end}},
    holds={{'kWPN_FIRE', 1.0, 1.2},{'kWPN_FIRE', 1.6, 1.8},{'kWPN_FIRE', 2.2, 2.4}},
    shots={{1.75,'usp'}}
}, {
    name='hip_and_ads', weapon=weapon, mode=0, wait=3, duration=12,
    steps={{.4, function()
        db.actor:set_actor_direction(0.65, 0)
        created = {}
        bodycam_gun_smoke.particles_object = count_particle
        RegisterScriptCallback('actor_on_weapon_fired', sample)
        RegisterScriptCallback('actor_on_update', track)
    end}, {11.7, check}},
    holds={{'kWPN_FIRE', 2, 3.45}, {'kWPN_ZOOM', 6.6, 11.3}, {'kWPN_FIRE', 7.8, 8.6}},
    shots={{.8,'before'}, {2.57,'hip'}, {3.85,'after'}, {8.18,'ads'}}
}, hk_case(false), hk_case(true), probe}})
