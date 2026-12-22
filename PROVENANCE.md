# Provenance

Shaders and scripts retain their upstream authorship. Derived files include Bodycam integration changes; original authors are credited in [README.md](README.md).

The hashes below are the first 16 hexadecimal characters of SHA256 for the files in this source snapshot. Upstream descriptions identify their origins; they are not hashes of upstream releases.

| File | SHA256 (16) | Origin |
| --- | --- | --- |
| `gamedata/configs/mod_pip_objective_offsets_gamma_patch.ltx` | `51cc904a18f97c26` | new in the bodycam fork |
| `gamedata/configs/mod_pip_optic_physical_specs_gamma_patch.ltx` | `f1bf08823e8004b6` | new in the bodycam fork |
| `gamedata/configs/mod_system_scope_glass.ltx` | `c166ea55823db736` | new in the bodycam fork |
| `gamedata/configs/mod_system_zzzzzzzzzz_gamma_patch_ads_lock.ltx` | `2cf3e108fee0be13` | new in the bodycam fork (ADS lock) |
| `gamedata/configs/mod_system_zzzzzzzzzz_gamma_patch_sprint_sound_fixes.ltx` | `0c414663c4055f9e` | new in the bodycam fork (weapon sprint sound fixes) |
| `gamedata/configs/mod_system_zzzzzzzzzz_gamma_patch_g36c_spec_devo.ltx` | `49e052220d41de6c` | new in the bodycam fork (G36C Spec. Op D-EVO as a glass optic) |
| `gamedata/sounds/gamma_patch/sprint/rifle_short.ogg` | `7e56135d7231df34` | new in the bodycam fork (weapon sprint sound fixes) |
| `gamedata/sounds/gamma_patch/sprint/smg_short.ogg` | `6e49847588772826` | new in the bodycam fork (weapon sprint sound fixes) |
| `gamedata/configs/mod_system_zzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzz_pip_3dss_contract.ltx` | `4c6eccb6a625f3f0` | PiP 3DSS PiP Compat Patch 1.9 (TheLostInPlace) (identical) |
| `gamedata/configs/text/eng/ui_lua_fatal_window.xml` | `048bd0eb91b0c696` | Bodycam core gamedata (identical) |
| `gamedata/configs/text/eng/ui_mm_modded_exes.xml` | `6d5db639a4871b5b` | Bodycam core gamedata (identical) |
| `gamedata/configs/text/eng/ui_st_3d_scopes_reticle_glow.xml` | `c1c55e79cd5f068b` | new in the bodycam fork |
| `gamedata/configs/text/rus/ui_lua_fatal_window.xml` | `b30210565c617b9b` | Bodycam core gamedata (identical) |
| `gamedata/configs/text/rus/ui_mm_modded_exes.xml` | `80622bd38a9ee5fa` | Bodycam core gamedata (identical) |
| `gamedata/configs/unlocalizers/unlocalizer_modded_exes_item_weapon.ltx` | `78b04455aa15c4f7` | Bodycam core gamedata (identical) |
| `gamedata/scripts/_g_patches.script` | `e9c3d1a9d1959578` | Bodycam core gamedata (identical) |
| `gamedata/scripts/_imgui_groups.script` | `d7adfcc945f43289` | Bodycam core gamedata (identical) |
| `gamedata/scripts/aaa_sound_object_patch.script` | `b3bbad104fb88626` | Bodycam core gamedata (identical) |
| `gamedata/scripts/aaaa_script_fixes_mp.script` | `a09633d79b5d7999` | Bodycam core gamedata (identical) |
| `gamedata/scripts/axr_main.script` | `bc0adc2bb69edb2b` | Bodycam core gamedata (identical); Anomaly 1.5.x axr_main (Alundaio) with Monolith callback ordering (Kutez) and Tactical Compass's (explorerbee) `actor_map_location_added` callback entry |
| `gamedata/scripts/actor_effects.script` | `fc4d7d3732a40b85` | GAMMA 3D PDA and Headlamp Animations (modified); GAMMA script performance overrides (modified); rebased on the G.A.M.M.A. 0.9.5.1 copy |
| `gamedata/scripts/svu_custom_inspects.script` | `c10c4739b02b6076` | SVU Reanimation & Remodel (BarryBogs); right-click cancels only its own inspect |
| `gamedata/scripts/grok_doom_weapons_inspect.script` | `d45e6c2f1c6c087a` | Doom-like weapon inspection (Grokitach), G.A.M.M.A. 0.9.5.1 copy (modified); the first-draw inspect starts only after the draw has finished |
| `gamedata/scripts/ver_fast_pistol_swap.script` | `c3a327eb7e789737` | Fast Pistol Swap (Verdatim); a draw timed to its own scripted sound keeps its speed |
| `gamedata/scripts/vks_custom.script` | `d5fa8a4790dfe591` | VSSK Reanimation (BarryBogs), Winchester 1892 (billwa) copy; right-click cancels only its own inspect |
| `gamedata/scripts/bodycam_landing.script` | `ae3b7fb35893d51d` | new in the bodycam fork (landing scale shared by the two landing scripts) |
| `gamedata/scripts/liz_inertia_expanded_mcm.script` | `2c2d2ccfeb84ce9e` | Weapon Inertia Expanded (lizzardman); the ignored "crouch jitter blocked by aim" option removed (aiming always blocks it) |
| `gamedata/scripts/lower_weapon_sprint.script` | `a6cea787e9a6bf22` | Lower Weapon Sprint (Skieppy, Spaicrab), G.A.M.M.A. 0.9.5.1 copy (modified); lowers an idle weapon in the sprint notification, and leaves the lowering to Bodycam's Sprint Transition while it is on |
| `gamedata/scripts/liz_inertia_expanded.script` | `91f610398d60d539` | Weapon Inertia Expanded (lizzardman); installed GAMMA script-performance overrides preserved; Classic ADS lean continuity fix; landing scaled by impact speed under Movement Physics |
| `gamedata/scripts/camera_reanim_project.script` | `4359facb437070d4` | Camera Reanimation INERTIA (IENCE), G.A.M.M.A. 0.9.5.1 copy with Oleh's rework (modified): landing scaled by impact speed under Movement Physics |
| `gamedata/scripts/pip_physical_glass.script` | `b0497a9c88e3651e` | new in the bodycam fork (moved from the engine core gamedata); wraps 3DSS 5.02's `z_3dss_lens_hider` |
| `gamedata/scripts/bodycam_magnifier_hud.script` | `13c85ab5d4259fef` | Compatibility callback using 3DSS 5.02's public `hud_adjust_owner` API; no upstream script copied |
| `gamedata/scripts/hud_adjust_owner.script` | `a81b5a1d6a7832c7` | 3DSS for GAMMA 410 5.03 (Redotix99, Andtheherois, party50) (modified); keeps the Weapon Cover Tilt pose while tilt is active |
| `gamedata/scripts/magnifier_switch.script` | `2de3e5ddabd85865` | 3DSS for GAMMA 410 5.03 (Redotix99, Andtheherois, party50) (modified); keeps the Weapon Cover Tilt pose while tilt is active |
| `gamedata/scripts/scripted_canted_irons.script` | `c49f26bc71f74910` | 3DSS for GAMMA 410 5.03 (Redotix99, Andtheherois, party50) (modified); keeps the Weapon Cover Tilt pose while tilt is active |
| `gamedata/scripts/callbacks_gameobject.script` | `f94f7e5d504c27d6` | Bodycam core gamedata (identical) |
| `gamedata/scripts/dxml_core.script` | `3d4e56a8d332525d` | Bodycam core gamedata (identical); Modded Exes DXML (demonized) with a query speed-up |
| `gamedata/scripts/Free_ZoomV2_mcm.script` | `7a04b9f420432229` | Bodycam inert override of 3DSS for GAMMA Free Zoom; no upstream implementation copied |
| `gamedata/scripts/free_zoom_hud_fov_patch.script` | `7068a49fc5cbb8e0` | Bodycam inert override of 3DSS for GAMMA Free Zoom; no upstream implementation copied |
| `gamedata/scripts/z_3dss_scope_late.script` | `2893c3df7e195a19` | Bodycam inert override of 3DSS for GAMMA 5.06's late scope marks pass; no upstream implementation copied |
| `gamedata/scripts/lam2.script` | `5079580c1fa1a152` | FDDA Redone 447 (modified); GAMMA script performance overrides (modified) |
| `gamedata/scripts/ltx_help_ex.script` | `bbf403a749ebc60b` | Bodycam core gamedata (identical) |
| `gamedata/scripts/lua_help_ex.script` | `4a0bdfda5317db28` | Bodycam core gamedata (identical) |
| `gamedata/scripts/lua_help_imgui.script` | `c39fffb3886cc647` | Bodycam core gamedata (identical) |
| `gamedata/scripts/modded_exes_migration.script` | `041dba74c3b46d0e` | Bodycam core gamedata (identical) |
| `gamedata/scripts/modxml_lua_fatal_window.script` | `459d24efa60aabaf` | Bodycam core gamedata (identical) |
| `gamedata/scripts/options_builder.script` | `fc3697e9cb7342f9` | Bodycam core gamedata (identical) |
| `gamedata/scripts/options_modded_exes_3d_ballistics.script` | `3bfd0cdb18df1869` | Bodycam core gamedata (identical) |
| `gamedata/scripts/options_modded_exes_gameplay.script` | `4cc0c53f7e4956b8` | Bodycam core gamedata (identical) |
| `gamedata/scripts/options_modded_exes_gameplay_general.script` | `5b7fe6058e01fd1e` | Bodycam core gamedata (identical) |
| `gamedata/scripts/options_modded_exes_monsters.script` | `30613a357f4e07ed` | Bodycam core gamedata (identical) |
| `gamedata/scripts/options_modded_exes_optimizations.script` | `c13dc74aa8b2819b` | Bodycam core gamedata (identical) |
| `gamedata/scripts/options_modded_exes_stalkers.script` | `c8d90ce633c916fa` | Bodycam core gamedata (identical) |
| `gamedata/scripts/options_modded_exes_ui_hud.script` | `01de4214a14dd8f3` | Bodycam core gamedata (identical) |
| `gamedata/scripts/options_modded_exes_visual.script` | `ba5e8377dc559034` | Bodycam core gamedata (identical) |
| `gamedata/scripts/options_modded_exes_weapons.script` | `3df2c920c6499811` | Bodycam core gamedata (identical) |
| `gamedata/scripts/ui_options_modded_exes.script` | `569b9b0c45e91425` | Bodycam core gamedata (identical) |
| `gamedata/scripts/slaxml.script` | `46e376d1878aaf44` | Bodycam core gamedata (identical) |
| `gamedata/scripts/stealth_nvg.script` | `66d644e4767c29a8` | Stealth Overhaul xcvb v2.31 (modified); the delayed NVG assignment checks storage and finds its NPC again by id |
| `gamedata/scripts/perk_based_artefacts.script` | `3cb8662c1079f323` | G.A.M.M.A. Artefacts Reinvention (modified); initialization reads shared while it runs |
| `gamedata/scripts/z_3dss_weapon_kits.script` | `327c0b9cf4deddba` | 3DSS for GAMMA 410 5.03 (Redotix99, Andtheherois, party50) (modified); weapon-kit section resolved when needed |
| `gamedata/scripts/guards_spawner.script` | `c516c0042e8961ee` | xcvb's Guards Spawner (modified, input `9ae0791e419dcb2f`); `on_enemy_eval` checks only the two NPCs' own squads, same rules |
| `gamedata/scripts/markers.script` | `fe17c22f1453bb76` | Tactical Compass 420 (explorerbee) (modified, input `2809f25251de5b8b`); settings read once per frame, disabled categories skip position lookups |
| `gamedata/scripts/markers_utils.script` | `52eba397eacfe222` | Tactical Compass 420 (explorerbee) (modified, input `62720b0d8ce5829a`); arrow texture set only when it changes |
| `gamedata/scripts/zz_hitch_catspaw_markers.script` | `8c528ab83b038c86` | new in the bodycam fork (drops the second same-frame Update of Catspaw HUD markers) |
| `gamedata/scripts/zz_hitch_drx_da_anomaly_updates.script` | `0aa4d3e9b5daae58` | new in the bodycam fork (Dynamic Anomalies per-anomaly updates through one actor_on_update handler) |
| `gamedata/scripts/reticle_scope_controls.script` | `c178deaf5f2bc513` | new in the bodycam fork (mark and zoom controls of the in-game Reticle Editor) |
| `gamedata/scripts/z_3d_scopes_reticle_editor.script` | `06fe3640b254ef1e` | new in the bodycam fork (the in-game Reticle Editor, ImGui) |
| `gamedata/scripts/z_3d_scopes_reticle_glow_mcm.script` | `be218f356e724238` | new in the bodycam fork (the Reticle Glow tab of the 3DSS for GAMMA MCM menu) |
| `gamedata/scripts/footstep_sounds.script` | `b18c44f7a21ba3fb` | Oleh's Extended MovementSFX, G.A.M.M.A. 0.9.5.1 copy (modified); movement sounds placed on the body |
| `gamedata/scripts/Footstep_script.script` | `3d36d6403968b1fa` | Audio Expansion (modified); footstep layers placed at the feet |
| `gamedata/scripts/z_beefs_nvgs.script` | `839904f3c6a33150` | Beef's NVG 189 (modified); FDDA Redone 447 (modified) |
| `gamedata/shaders/r3/depth_of_field.ps` | `d549288757365f6e` | Screen Space Shaders 23 (modified); Atmospherics 2.69 hotfix 1 SSS24 early out without weapon DOF |
| `gamedata/shaders/r3/models_reflex_reticle.ps` | `350e593d2f50808e` | 3DSS for GAMMA 410 5.02 (modified); PiP 3DSS PiP Compat Patch 1.9 (TheLostInPlace) (modified); reticle atlas integration |
| `gamedata/shaders/r3/models_reflex_reticle.h` | `ab9b24d224b1ca78` | 3DSS for GAMMA 410 5.03 (modified); PiP 3DSS PiP Compat Patch 1.9 (TheLostInPlace) (modified); reticle atlas integration; shared body of models_reflex_reticle*.ps |
| `gamedata/shaders/r3/models_reflex_reticle_3db.ps` | `1bc010b797845d8f` | 3DSS for GAMMA 410 5.03 (modified); PiP 3DSS PiP Compat Patch 1.9 (TheLostInPlace) (modified); reticle atlas integration |
| `gamedata/shaders/r3/models_reflex_reticle_simple.ps` | `b90f389ecb09bc15` | 3DSS for GAMMA 410 5.03 (modified); PiP 3DSS PiP Compat Patch 1.9 (TheLostInPlace) (modified); reticle atlas integration |
| `gamedata/shaders/r3/models_reflex_reticle_simple_3db.ps` | `caa5dac26b583042` | 3DSS for GAMMA 410 5.03 (modified); PiP 3DSS PiP Compat Patch 1.9 (TheLostInPlace) (modified); reticle atlas integration |
| `gamedata/shaders/r3/models_scope_glass.ps` | `1858d459a19f01b8` | new in the bodycam fork |
| `gamedata/shaders/r3/models_scope_glass.s` | `f9f37fafe96a1471` | new in the bodycam fork |
| `gamedata/shaders/r3/models_scope_glass.vs` | `6150f8dca3c6e838` | new in the bodycam fork |
| `gamedata/shaders/r3/models_scope_glass_deferred.ps` | `1f2e003f2666494e` | new in the bodycam fork |
| `gamedata/shaders/r3/models_scope_glass_deferred.s` | `3f62ede3f06400ce` | new in the bodycam fork |
| `gamedata/shaders/r3/models_scope_glass_deferred.vs` | `a7460846a2aca447` | new in the bodycam fork |
| `gamedata/shaders/r3/models_scope_glass_mesh.h` | `32e1e932c7cb1e57` | new in the bodycam fork |
| `gamedata/shaders/r3/models_scope_glass_shade.h` | `1479aee1c91eec39` | new in the bodycam fork |
| `gamedata/shaders/r3/models_scope_glass_shade.ps` | `4bedd867d3e10553` | new in the bodycam fork |
| `gamedata/shaders/r3/models_scope_glass_shade_nvg.ps` | `b52990fc86e01153` | new in the bodycam fork |
| `gamedata/shaders/r3/models_scope_glass_shade_edge.ps` | `b53fcd45f1d9e39b` | new in the bodycam fork (the inked lens edge drawn over the late reticle, r__svp_lens_edge_width) |
| `gamedata/shaders/r3/models_scope_reticle.ps` | `10ba1f89f86e1a93` | 3DSS for GAMMA 410 5.06 (modified); PiP 3DSS PiP Compat Patch 1.9 (TheLostInPlace) (modified); reticle atlas integration |
| `gamedata/shaders/r3/models_scope_reticle.s` | `c45fbbc45aff03c1` | 3DSS for GAMMA 410 5.02 (modified); PiP 3DSS PiP Compat Patch 1.9 (TheLostInPlace) (modified); reticle atlas integration |
| `gamedata/shaders/r3/models_scope_reticle_precise.s` | `e976cc92b9c509dd` | 3DSS for GAMMA 410 5.02 (modified); PiP 3DSS PiP Compat Patch 1.9 (TheLostInPlace) (modified); reticle atlas integration |
| `gamedata/shaders/r3/night_vision.h` | `ca49823cf714559c` | Better Beef NVG PiP Compat Patch 1.0 (TheLostInPlace) (modified), based on BetterBeefsNVGs (indiesunpraiser), including the GPNVG-18 stadium mask; Beef's NVG 189 (modified); Bodycam core gamedata (modified) |
| `gamedata/shaders/r3/reticle_atlas_reflex.h` | `1dfc3350f603c0ad` | new in the bodycam fork |
| `gamedata/shaders/r3/reticle_bitmap_sample.h` | `bdc67aeb5c56dc36` | new in the bodycam fork (shared bitmap reticle sampling helper for 3DSS scope shaders) |
| `gamedata/shaders/r3/reticle_pupil.h` | `9b821291edc8213d` | new in the bodycam fork (shared scope pupil / eyebox helper for 3DSS scope shaders) |
| `gamedata/shaders/r3/reticle_scope_view.h` | `056d881eeb9f2cb3` | new in the bodycam fork (shared scope view transform helper for 3DSS scope shaders) |
| `gamedata/shaders/r3/reticle_mark_switch.h` | `a08b1d4d3a16efc8` | new in the bodycam fork |
| `gamedata/shaders/r3/reticle_reflex_vertex.h` | `56da1819bdf848e7` | new in the bodycam fork |
| `gamedata/shaders/r3/scope_3dss_common.h` | `e2c9329cebb17f25` | 3DSS for GAMMA 410 5.05 (modified) |
| `gamedata/shaders/r3/scope_color_write.ps` | `b0c1eb7192accb3c` | 3DSS for GAMMA 410 5.02 (modified); PiP 3DSS PiP Compat Patch 1.9 (TheLostInPlace) (modified) |
| `gamedata/shaders/r3/scope_common.h` | `3bbf3b586d00513c` | 3DSS for GAMMA 410 5.03 (modified); PiP 3DSS PiP Compat Patch 1.9 (TheLostInPlace) (modified) |
| `gamedata/shaders/r3/scope_custom_image.h` | `b39773b7ff30d4de` | 3DSS for GAMMA 410 5.03 (modified); PiP 3DSS PiP Compat Patch 1.9 (TheLostInPlace) (modified) |
| `gamedata/shaders/r3/scope_custom_lens.h` | `9df35b0fff5c62af` | 3DSS for GAMMA 410 5.03 (modified); PiP 3DSS PiP Compat Patch 1.9 (TheLostInPlace) (modified) |
| `gamedata/shaders/r3/scope_custom_reticle.h` | `84ff9a1a003ad1a7` | 3DSS for GAMMA 410 5.05 (modified); PiP 3DSS PiP Compat Patch 1.9 (TheLostInPlace) (modified); reticle atlas integration; 5.05 flatten colours on the PiP bitmap reticle |
| `gamedata/shaders/r3/scope_custom_shadow.h` | `1fb5e70c29d9af6f` | 3DSS for GAMMA 410 5.03 (modified); PiP 3DSS PiP Compat Patch 1.9 (TheLostInPlace) (modified) |
| `gamedata/shaders/r3/scope_glass_pbr_material.h` | `17ef0dc3b3c77cc9` | new in the bodycam fork |
| `gamedata/shaders/r3/deffer_tree_branch_bump_d-hq_inst.vs` | `532edbc5676045b2` | Anomaly base shaders (modified: includes the instanced twin); instanced tree twin, new in the bodycam fork |
| `gamedata/shaders/r3/deffer_tree_bump-hq_inst.vs` | `7b50d91b64e60634` | Screen Space Shaders 23 (Ascii1457) (modified: per-instance tree rows); instanced tree twin, new in the bodycam fork |
| `gamedata/shaders/r3/deffer_tree_bump_d-hq_inst.vs` | `532edbc5676045b2` | Anomaly base shaders (modified: includes the instanced twin); instanced tree twin, new in the bodycam fork |
| `gamedata/shaders/r3/deffer_tree_bump_d_inst.vs` | `0712c73994a97f8b` | Anomaly base shaders (modified: includes the instanced twin); instanced tree twin, new in the bodycam fork |
| `gamedata/shaders/r3/deffer_tree_bump_inst.vs` | `b865a22df6e8f64e` | Screen Space Shaders 23 (Ascii1457) (modified: per-instance tree rows); instanced tree twin, new in the bodycam fork |
| `gamedata/shaders/r3/deffer_tree_flat_d_inst.vs` | `fbd60b35beb1d5af` | Anomaly base shaders (modified: includes the instanced twin); instanced tree twin, new in the bodycam fork |
| `gamedata/shaders/r3/deffer_tree_flat_inst.vs` | `b1fc5638334aef61` | Screen Space Shaders 23 (Ascii1457) (modified: per-instance tree rows); instanced tree twin, new in the bodycam fork |
| `gamedata/shaders/r3/deffer_tree_s_bump-hq_inst.vs` | `86d28f7bf83fcdeb` | Anomaly base shaders (modified: includes the instanced twin); instanced tree twin, new in the bodycam fork |
| `gamedata/shaders/r3/deffer_tree_s_bump_d-hq_inst.vs` | `5ddc534f41dee9a8` | Anomaly base shaders (modified: includes the instanced twin); instanced tree twin, new in the bodycam fork |
| `gamedata/shaders/r3/deffer_tree_s_bump_inst.vs` | `60f549c865e3d69a` | Screen Space Shaders 23 (Ascii1457) (modified: per-instance tree rows); instanced tree twin, new in the bodycam fork |
| `gamedata/shaders/r3/deffer_tree_s_flat_d_inst.vs` | `f0c6b3e09a6e2279` | Anomaly base shaders (modified: includes the instanced twin); instanced tree twin, new in the bodycam fork |
| `gamedata/shaders/r3/deffer_tree_s_flat_inst.vs` | `b07be1a09997a1f4` | Screen Space Shaders 23 (Ascii1457) (modified: per-instance tree rows); instanced tree twin, new in the bodycam fork |
| `gamedata/shaders/r3/shadow_direct_tree_aref_inst.vs` | `8b38305c52d1b667` | Anomaly base shaders (modified: includes the instanced twin); instanced tree twin, new in the bodycam fork |
| `gamedata/shaders/r3/shadow_direct_tree_inst.vs` | `2db8429cb33f4b8c` | Screen Space Shaders 23 (Ascii1457) (modified: per-instance tree rows); instanced tree twin, new in the bodycam fork |
| `gamedata/shaders/r3/shadow_direct_tree_s_aref_inst.vs` | `2f90d646112082ae` | Anomaly base shaders (modified: includes the instanced twin); instanced tree twin, new in the bodycam fork |
| `gamedata/shaders/r3/shadow_direct_tree_s_inst.vs` | `c53eaba630c3a326` | Anomaly base shaders (modified: includes the instanced twin); instanced tree twin, new in the bodycam fork |
| `gamedata/textures/scope_glass/wpn_scope_pso_1m2-1_lens_diff.dds` | `b911eed8198c7971` | new in the bodycam fork |
| `gamedata/textures/scope_glass/wpn_scope_pso_1m2-1_lens_diff.thm` | `5a788cc65e8e7b8c` | new in the bodycam fork |
| `gamedata/textures/wpn/scope_reticles/1p59.dds` | `d9e4daae1ea69363` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `reticle_sources/wpn/scope_reticles/1p59.reticle.ini` | `67583a9d86a9a59b` | new in the bodycam fork (vector reticle settings) |
| `reticle_sources/wpn/scope_reticles/1p59.svg` | `dc1ebe02b3b009bd` | new in the bodycam fork (vector reticle drawing of the 1P59 with its turning dial, traced from the 3DSS bitmap by a one-off script (straight strokes fitted as exact rectangles, glyphs traced)) |
| `gamedata/textures/wpn/scope_reticles/acog_2x.dds` | `3f7b5f3da6a64cfa` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `reticle_sources/wpn/scope_reticles/acog_2x.reticle.ini` | `995c63594c7be3d9` | new in the bodycam fork (vector reticle settings: fibre and tritium light) |
| `reticle_sources/wpn/scope_reticles/acog_2x.svg` | `a16859cb26bb8f3e` | new in the bodycam fork (vector reticle drawing of the ACOG 2x / Trijicon TA47 triangle, 9.2 MOA, traced from the 3DSS bitmap by a one-off script (straight strokes fitted as exact rectangles, glyphs traced)) |
| `gamedata/textures/wpn/scope_reticles/cortex/dr_1f/cortex.dds` | `7cb8d0a0e921bad5` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `reticle_sources/wpn/scope_reticles/cortex/dr_1f/cortex.reticle.ini` | `ab91a9fa1b886a79` | new in the bodycam fork (vector reticle settings) |
| `reticle_sources/wpn/scope_reticles/cortex/dr_1f/cortex.svg` | `50f64fdb311d47e1` | new in the bodycam fork (vector reticle drawing; the engine's `tools/reticle_vector/svg_to_vector` builds the `.dds` beside it) |
| `gamedata/textures/wpn/scope_reticles/cortex/ebr9/cortex.dds` | `a58199e07c128bde` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `reticle_sources/wpn/scope_reticles/cortex/ebr9/cortex.reticle.ini` | `40da8de1ee7724d0` | new in the bodycam fork (vector reticle settings) |
| `reticle_sources/wpn/scope_reticles/cortex/ebr9/cortex.svg` | `7994ac1c96f7b4bd` | new in the bodycam fork (vector reticle drawing; the engine's `tools/reticle_vector/svg_to_vector` builds the `.dds` beside it) |
| `gamedata/textures/wpn/scope_reticles/shorty/dr_1f/shorty.dds` | `f84ff2eb307def1a` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `reticle_sources/wpn/scope_reticles/shorty/dr_1f/shorty.reticle.ini` | `08042d24a358ce17` | new in the bodycam fork (vector reticle settings) |
| `reticle_sources/wpn/scope_reticles/shorty/dr_1f/shorty.svg` | `50f64fdb311d47e1` | new in the bodycam fork (vector reticle drawing; the engine's `tools/reticle_vector/svg_to_vector` builds the `.dds` beside it) |
| `gamedata/textures/wpn/wpn_addon_scope_eotech_crosshair_dot.dds` | `ccf4d5663e26054c` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `reticle_sources/wpn/wpn_addon_scope_eotech_crosshair_dot.reticle.ini` | `d5c04824f793c916` | new in the bodycam fork (vector reticle settings) |
| `reticle_sources/wpn/wpn_addon_scope_eotech_crosshair_dot.svg` | `fe8475463f8279f8` | new in the bodycam fork (vector reticle drawing; the engine's `tools/reticle_vector/svg_to_vector` builds the `.dds` beside it) |
| `reticle_sources/wpn/wpn_addon_scope_eotech_crosshair_dot_speckle.dds` | `d736ab5ed5456672` | new in the bodycam fork (holographic grain mask) |
| `gamedata/configs/mod_system_z_vector_reticles.ltx` | `5217019f4b83d280` | napo1emon, pull request #6 (Mark Switch counts and 3DSS settings for the vector reticles) |
| `gamedata/textures/wpn/crosshair_red_dot_simple.dds` | `73286461035ad147` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `gamedata/textures/wpn/holo_sight_laser_speckle.dds` | `d736ab5ed5456672` | napo1emon, pull request #6 (grain image) |
| `gamedata/textures/wpn/prs/wpn_addon_crosshair_pk1_obzor.dds` | `e90be11145e78d79` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `gamedata/textures/wpn/prs/wpn_crosshair_pk120_valday.dds` | `6eb3427931e158b1` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `gamedata/textures/wpn/scope_reticles/1p29.dds` | `1ede8a117eda9470` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `gamedata/textures/wpn/scope_reticles/1p78.dds` | `8fe15f2048f4f2d2` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `gamedata/textures/wpn/scope_reticles/1pn93.dds` | `133bd2b95c12d1d5` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `gamedata/textures/wpn/scope_reticles/1pn93t.dds` | `15b58acafefc5f7d` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `gamedata/textures/wpn/scope_reticles/acog/ta11_donut/acog_lum_centered.dds` | `9b65749f67c3b389` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `gamedata/textures/wpn/scope_reticles/acog/ta11e_chevron/acog_lum_centered.dds` | `3b25c3d8d201e56b` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `gamedata/textures/wpn/scope_reticles/acog/ta31_300blk/acog_lum_centered.dds` | `928420782e4f4b82` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `gamedata/textures/wpn/scope_reticles/acog/ta31_crosshair/acog_lum_centered.dds` | `06d7f18a4cfa3d04` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `gamedata/textures/wpn/scope_reticles/acog/ta31_rco_chevron/acog_lum_centered.dds` | `f00209d4cebd093d` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `gamedata/textures/wpn/scope_reticles/acog/ta31h_horseshoe_dot/acog_lum_centered.dds` | `24f837c4296b2627` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `gamedata/textures/wpn/scope_reticles/acog/ta33_horseshoe_dot/acog_lum_centered.dds` | `73f5d930c2f70b30` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `gamedata/textures/wpn/scope_reticles/acog/ta50_crosshair/acog_lum_centered.dds` | `d6e72236ef5172a0` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `gamedata/textures/wpn/scope_reticles/aug.dds` | `fcd62d90fb420b2b` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `gamedata/textures/wpn/scope_reticles/bravo4.dds` | `dcf4cb7e349ebdef` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `gamedata/textures/wpn/scope_reticles/c79.dds` | `a0c9b02f87b3c4f0` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `gamedata/textures/wpn/scope_reticles/cortex/acss_raptor_m10s/cortex.dds` | `f18f4c1d1b6982ca` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `gamedata/textures/wpn/scope_reticles/cortex/dr_tr_1_illum/cortex.dds` | `7d23abc35a91d5c0` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `gamedata/textures/wpn/scope_reticles/cortex/eotech_vudu/cortex.dds` | `c47cb838057c7d26` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `gamedata/textures/wpn/scope_reticles/cortex/sr4/cortex.dds` | `6deb7a30d62d1b21` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `gamedata/textures/wpn/scope_reticles/cqbss/7.62_cmr_w/leupold_cross.dds` | `ff6fa1a58cafe3b7` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `gamedata/textures/wpn/scope_reticles/cqbss/acss_griffin_mil/leupold_cross.dds` | `a62c25bcd1b64ea2` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `gamedata/textures/wpn/scope_reticles/cqbss/acss_griffin_mil_m8/leupold_cross.dds` | `2daae5530f2513fa` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `gamedata/textures/wpn/scope_reticles/cqbss/eotech_vudu/leupold_cross.dds` | `bf30b4a62866544c` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `gamedata/textures/wpn/scope_reticles/cqbss/h_27d/leupold_cross.dds` | `6165693537f40c10` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `gamedata/textures/wpn/scope_reticles/cqbss/m_tmr/leupold_cross.dds` | `cea547eabdfb5d0e` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `gamedata/textures/wpn/scope_reticles/crosswire.dds` | `6965bd18c76f0b1c` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `gamedata/textures/wpn/scope_reticles/diavari.dds` | `bdc896d703f35b33` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `gamedata/textures/wpn/scope_reticles/duplex.dds` | `9e2c1e2c08e91c89` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `gamedata/textures/wpn/scope_reticles/elcan.dds` | `2aef5f462e16722d` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `gamedata/textures/wpn/scope_reticles/g36.dds` | `c7a9bf01c4f6e1bc` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `gamedata/textures/wpn/scope_reticles/gun_scopes/k98/fma1/march_fml1.dds` | `004f1c29f7026857` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `gamedata/textures/wpn/scope_reticles/gun_scopes/k98/fma1/march_fml1_nv.dds` | `004f1c29f7026857` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `gamedata/textures/wpn/scope_reticles/gun_scopes/k98/fml/march_fml1_nv.dds` | `3246337cbf7270f6` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `gamedata/textures/wpn/scope_reticles/gun_scopes/k98/fml_mb/march_fml1_nv.dds` | `a9d3b8eb16b126ea` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `gamedata/textures/wpn/scope_reticles/gun_scopes/k98/fml_t1/march_fml1_nv.dds` | `b63497cab82f0852` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `gamedata/textures/wpn/scope_reticles/gun_scopes/k98/fml_tr1h/march_fml1_nv.dds` | `6f92985237e7a2e3` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `gamedata/textures/wpn/scope_reticles/gun_scopes/l98a1/atacr_milr/tmoa.dds` | `7d5366d7119069f6` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `gamedata/textures/wpn/scope_reticles/gun_scopes/l98a1/atacr_moar/tmoa.dds` | `84c1a16b7c70ee61` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `gamedata/textures/wpn/scope_reticles/gun_scopes/l98a1/genii/tmoa.dds` | `3259814514cee0b6` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `gamedata/textures/wpn/scope_reticles/gun_scopes/l98a1/p3l/tmoa.dds` | `4fb3dc68b5373d90` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `gamedata/textures/wpn/scope_reticles/gun_scopes/l98a1/p4fl/tmoa.dds` | `8d73d2946f1a42a5` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `gamedata/textures/wpn/scope_reticles/gun_scopes/rem700/fine_duplex/march_unic.dds` | `2195ed87c75e4eeb` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `gamedata/textures/wpn/scope_reticles/gun_scopes/rem700/fine_duplex/march_unic_new.dds` | `2195ed87c75e4eeb` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `gamedata/textures/wpn/scope_reticles/gun_scopes/rem700/firedot_duplex/march_unic.dds` | `0c9f7ed462db37c9` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `gamedata/textures/wpn/scope_reticles/gun_scopes/rem700/firedot_duplex/march_unic_new.dds` | `0c9f7ed462db37c9` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `gamedata/textures/wpn/scope_reticles/gun_scopes/rem700/firedot_tri-moa/march_unic.dds` | `1b2d3a538b5431fb` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `gamedata/textures/wpn/scope_reticles/gun_scopes/rem700/firedot_tri-moa/march_unic_new.dds` | `1b2d3a538b5431fb` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `gamedata/textures/wpn/scope_reticles/gun_scopes/rem700/impact-23-moa/march_unic.dds` | `3dd30ae99dc61ba2` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `gamedata/textures/wpn/scope_reticles/gun_scopes/rem700/impact-23-moa/march_unic_new.dds` | `fff1f1f5c2c69d30` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `gamedata/textures/wpn/scope_reticles/gun_scopes/rem700/impact-29-moa/march_unic.dds` | `b7753ebb9714148e` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `gamedata/textures/wpn/scope_reticles/gun_scopes/rem700/impact-29-moa/march_unic_new.dds` | `b7753ebb9714148e` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `gamedata/textures/wpn/scope_reticles/gun_scopes/rem700/tmoa/march_unic.dds` | `c5545f7891c8f09a` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `gamedata/textures/wpn/scope_reticles/gun_scopes/rem700/tmoa/march_unic_new.dds` | `c5545f7891c8f09a` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `gamedata/textures/wpn/scope_reticles/hamr.dds` | `f112be9204b6145b` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `gamedata/textures/wpn/scope_reticles/leupold_devo.dds` | `f3f8c1a6a7d0de30` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `gamedata/textures/wpn/scope_reticles/march_fmc3.dds` | `fcd8b0c74f361a1c` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `gamedata/textures/wpn/scope_reticles/marchf/fma1/march_fmc3.dds` | `fcd8b0c74f361a1c` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `gamedata/textures/wpn/scope_reticles/marchf/fml/march_fmc3.dds` | `0e1dc6be6d550ebf` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `gamedata/textures/wpn/scope_reticles/marchf/fml_mb/march_fmc3.dds` | `7bf34bb17ef01346` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `gamedata/textures/wpn/scope_reticles/marchf/fml_t1/march_fmc3.dds` | `23474b53e53ba03b` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `gamedata/textures/wpn/scope_reticles/marchf/fml_tr1h/march_fmc3.dds` | `b7ac3d22e1bba044` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `gamedata/textures/wpn/scope_reticles/monstrum.dds` | `093dd970856be3c1` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `gamedata/textures/wpn/scope_reticles/ncstar.dds` | `1a4836b1f20e73ab` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `gamedata/textures/wpn/scope_reticles/pgo7.dds` | `7e5976fccf976956` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `gamedata/textures/wpn/scope_reticles/pn23.dds` | `e7b44cd742e9d43a` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `gamedata/textures/wpn/scope_reticles/po4.dds` | `7c379fda8416989c` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `gamedata/textures/wpn/scope_reticles/posp6x.dds` | `21da50288bff8198` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `gamedata/textures/wpn/scope_reticles/ps320.dds` | `b0537d058dc636eb` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `gamedata/textures/wpn/scope_reticles/pso1.dds` | `5951693ebb49643e` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `gamedata/textures/wpn/scope_reticles/pso1m21.dds` | `3a7bc3e8c6f640c9` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `gamedata/textures/wpn/scope_reticles/pu.dds` | `f9a26e5f3f04da48` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `gamedata/textures/wpn/scope_reticles/razor/sai6.dds` | `d910b1b2bab0bb2c` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `gamedata/textures/wpn/scope_reticles/razor/vortex.dds` | `4f8ec9ff5c4c4d63` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `gamedata/textures/wpn/scope_reticles/shorty/acss_raptor_m10s/shorty.dds` | `7569e303996cb21d` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `gamedata/textures/wpn/scope_reticles/shorty/dr_tr_1/shorty.dds` | `a72cf5e34f8242d0` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `gamedata/textures/wpn/scope_reticles/shorty/fmc1/shorty.dds` | `22f11092ce530ae5` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `gamedata/textures/wpn/scope_reticles/shorty/fmc2/shorty.dds` | `43d868ed5482c831` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `gamedata/textures/wpn/scope_reticles/shorty/fmc3/shorty.dds` | `cfda71f8f7bbc7af` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `gamedata/textures/wpn/scope_reticles/shorty/sr4/shorty.dds` | `8a814c9e26b61610` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `gamedata/textures/wpn/scope_reticles/susat_lum.dds` | `6c986c2399d67067` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `gamedata/textures/wpn/scope_reticles/susat_red/susat_lum.dds` | `0cf5a5eaebdfb827` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `gamedata/textures/wpn/scope_reticles/tac30/ballistic_cq_v1/tac30.dds` | `b13fe550fb46ad79` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `gamedata/textures/wpn/scope_reticles/tac30/ballistic_cq_v2/tac30.dds` | `37ead60f31d96ba2` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `gamedata/textures/wpn/scope_reticles/trihawk.dds` | `e63aabdd473d4ff9` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `gamedata/textures/wpn/scope_reticles/vortex.dds` | `a574c8a63004879e` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `gamedata/textures/wpn/scope_reticles/vulcan.dds` | `41ce603aa46c52a7` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `gamedata/textures/wpn/wpn_addon_crosshair_docter_dynamic.dds` | `a601c965ab62c1eb` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `gamedata/textures/wpn/wpn_addon_crosshair_red_dot.dds` | `55b168eeb4271862` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `gamedata/textures/wpn/wpn_addon_crosshair_uh1.dds` | `c02bcff64845e9c2` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `gamedata/textures/wpn/wpn_crosshair_boss_xe.dds` | `96362b13a92f3617` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `gamedata/textures/wpn/wpn_crosshair_he510.dds` | `e5227a2f8b571eff` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `gamedata/textures/wpn/wpn_crosshair_pk6.dds` | `d01d31d856a38279` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `gamedata/textures/wpn/wpn_crosshair_rakurs_dynamic_far.dds` | `8e1631448c574a84` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `gamedata/textures/wpn/wpn_crosshair_romeo4_reticles.dds` | `09a25ed26956a75f` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `gamedata/textures/wpn/wpn_crosshair_romeo8_reticles.dds` | `7bd0a4bb1b05d6e3` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `gamedata/textures/wpn/wpn_crosshair_specter_hco_reticle.dds` | `e9650667ab2c8698` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `gamedata/textures/wpn/wpn_ekp8_18_mark.dds` | `c52d6ae7fa7e5513` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `gamedata/textures/wpn/wpn_mepro_crosshair.dds` | `b298949efc67ab3a` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `gamedata/textures/wpn/wpn_okp2_reticle_dynamic.dds` | `b903704f1decf355` | napo1emon, pull request #6 (vector reticle atlas, replaces the 3DSS or GAMMA bitmap at this path) |
| `gamedata/scripts/z_mark_switch.script` | `592d0816e3daa59e` | Mark Switch (party_50; 3DSS for GAMMA 410 5.06 copy); Bodycam integration and shared direct selection |
| `gamedata/shaders/r3/deffer_detail_s_flat.vs` | `adcf2654814c3c29` | Screen Space Shaders 23 (Ascii1457) (modified); TheLostInPlace xray-monolith `fps-clean` row reads (modified) (grass optimisation option; from xray-monolith-bodycam-grass-optimisation-patch cb729db) |
| `gamedata/shaders/r3/deffer_detail_s_flat_inst.vs` | `3fb55cf62d42c218` | TheLostInPlace xray-monolith `fps-clean` (identical) (grass optimisation option; from xray-monolith-bodycam-grass-optimisation-patch cb729db) |
| `gamedata/shaders/r3/deffer_detail_s_flat_inst_merge.vs` | `32562f67d516666e` | TheLostInPlace xray-monolith `fps-clean` (identical) (grass optimisation option; from xray-monolith-bodycam-grass-optimisation-patch cb729db) |
| `gamedata/shaders/r3/deffer_detail_s_flat_inst_merge_occ.vs` | `8a0b0f88543f8010` | TheLostInPlace xray-monolith `fps-clean` (identical) (grass optimisation option; from xray-monolith-bodycam-grass-optimisation-patch cb729db) |
| `gamedata/shaders/r3/deffer_detail_s_flat_inst_merge_occ_thin.vs` | `bf93a689703e3471` | TheLostInPlace xray-monolith `fps-clean` (identical) (grass optimisation option; from xray-monolith-bodycam-grass-optimisation-patch cb729db) |
| `gamedata/shaders/r3/deffer_detail_s_flat_inst_merge_thin.vs` | `99e6af9705265d63` | TheLostInPlace xray-monolith `fps-clean` (identical) (grass optimisation option; from xray-monolith-bodycam-grass-optimisation-patch cb729db) |
| `gamedata/shaders/r3/deffer_detail_w_flat.vs` | `006d1d51cc9ddf51` | TheLostInPlace xray-monolith `fps-clean` (modified, SSS 23 base) (grass optimisation option; from xray-monolith-bodycam-grass-optimisation-patch cb729db) |
| `gamedata/shaders/r3/deffer_detail_w_flat_inst.vs` | `9a4ab5f492fff490` | TheLostInPlace xray-monolith `fps-clean` (identical) (grass optimisation option; from xray-monolith-bodycam-grass-optimisation-patch cb729db) |
| `gamedata/shaders/r3/deffer_detail_w_flat_inst_merge.vs` | `d13c7ad35faa5667` | TheLostInPlace xray-monolith `fps-clean` (identical) (grass optimisation option; from xray-monolith-bodycam-grass-optimisation-patch cb729db) |
| `gamedata/shaders/r3/deffer_detail_w_flat_inst_merge_occ.vs` | `1dcb90aa4dae8a2f` | TheLostInPlace xray-monolith `fps-clean` (identical) (grass optimisation option; from xray-monolith-bodycam-grass-optimisation-patch cb729db) |
| `gamedata/shaders/r3/deffer_detail_w_flat_inst_merge_occ_thin.vs` | `dd41883b747380f7` | TheLostInPlace xray-monolith `fps-clean` (identical) (grass optimisation option; from xray-monolith-bodycam-grass-optimisation-patch cb729db) |
| `gamedata/shaders/r3/deffer_detail_w_flat_inst_merge_thin.vs` | `dc7aa20e682d1ec8` | TheLostInPlace xray-monolith `fps-clean` (identical) (grass optimisation option; from xray-monolith-bodycam-grass-optimisation-patch cb729db) |
| `gamedata/shaders/r3/deffer_grass.vs` | `9354e66bd766f72f` | Screen Space Shaders 23 (Ascii1457) (modified; jitter as in SSS 24); PiP Grass Optimization Patch 4.0.0 (TheLostInPlace) bender early-out; TheLostInPlace xray-monolith `fps-clean` row reads (modified); blade direction and lean for the grass blade normals from Atmospherics 2.69 hotfix 1 SSS24 (modified) (grass optimisation option; from xray-monolith-bodycam-grass-optimisation-patch cb729db) |
| `gamedata/shaders/r3/deffer_grass_inst.vs` | `934431f94db15337` | Bodycam, the twin pattern of TheLostInPlace xray-monolith `fps-clean` (grass optimisation option; from xray-monolith-bodycam-grass-optimisation-patch cb729db) |
| `gamedata/shaders/r3/deffer_grass_inst_merge.vs` | `54e5c9601d27cf1b` | Bodycam, the twin pattern of TheLostInPlace xray-monolith `fps-clean` (grass optimisation option; from xray-monolith-bodycam-grass-optimisation-patch cb729db) |
| `gamedata/shaders/r3/deffer_grass_inst_merge_occ.vs` | `938a58c7223eaf6c` | Bodycam, the twin pattern of TheLostInPlace xray-monolith `fps-clean` (grass optimisation option; from xray-monolith-bodycam-grass-optimisation-patch cb729db) |
| `gamedata/shaders/r3/deffer_grass_inst_merge_occ_thin.vs` | `a405e54d8fdfc42d` | Bodycam, the twin pattern of TheLostInPlace xray-monolith `fps-clean` (grass optimisation option; from xray-monolith-bodycam-grass-optimisation-patch cb729db) |
| `gamedata/shaders/r3/deffer_grass_inst_merge_thin.vs` | `6acc5ddefdd1b4b0` | Bodycam, the twin pattern of TheLostInPlace xray-monolith `fps-clean` (grass optimisation option; from xray-monolith-bodycam-grass-optimisation-patch cb729db) |
| `gamedata/shaders/r3/deffer_tree_branch_bump-hq.vs` | `242b331b1f4ed9ea` | PiP Grass Optimization Patch 4.0.0 (TheLostInPlace) (modified); Screen Space Shaders 23 (Ascii1457) (modified) (grass optimisation option; from xray-monolith-bodycam-grass-optimisation-patch cb729db) |
| `gamedata/shaders/r3/deffer_tree_branch_flat.vs` | `624386cd457e22c9` | PiP Grass Optimization Patch 4.0.0 (TheLostInPlace) (modified); Screen Space Shaders 23 (Ascii1457) (modified) (grass optimisation option; from xray-monolith-bodycam-grass-optimisation-patch cb729db) |
| `gamedata/shaders/r3/details_blend.s` | `e11686a09d4e5c3c` | Atmospherics 2.69 RC8.2 (identical): Screen Space Shaders 23 with per-level PBR grass textures (grass optimisation option; from xray-monolith-bodycam-grass-optimisation-patch cb729db) |
| `gamedata/shaders/r3/dt_inst.h` | `a6a333fe2238b1df` | TheLostInPlace xray-monolith `fps-clean` (identical) (grass optimisation option; from xray-monolith-bodycam-grass-optimisation-patch cb729db) |
| `gamedata/shaders/r3/dt_occ_box.ps` | `2d6357173814cb86` | TheLostInPlace xray-monolith `fps-clean` (identical) (grass optimisation option; from xray-monolith-bodycam-grass-optimisation-patch cb729db) |
| `gamedata/shaders/r3/dt_occ_box.vs` | `29de35637d863bd2` | TheLostInPlace xray-monolith `fps-clean` (identical) (grass optimisation option; from xray-monolith-bodycam-grass-optimisation-patch cb729db) |
| `gamedata/shaders/r3/dt_occ_expand.cs` | `f2cbf7759770fa46` | TheLostInPlace xray-monolith `fps-clean` (identical) (grass optimisation option; from xray-monolith-bodycam-grass-optimisation-patch cb729db) |
| `gamedata/shaders/r3/dt_occ_pack.cs` | `67969558af5c19be` | TheLostInPlace xray-monolith `fps-clean` (identical) (grass optimisation option; from xray-monolith-bodycam-grass-optimisation-patch cb729db) |
| `gamedata/shaders/r3/dt_res_copy.cs` | `110f1f6d1a846824` | TheLostInPlace xray-monolith `fps-clean` (identical) (grass optimisation option; from xray-monolith-bodycam-grass-optimisation-patch cb729db) |
| `gamedata/shaders/r3/dt_res_copy_ex.cs` | `941666b83abb0f74` | TheLostInPlace xray-monolith `fps-clean` (identical) (grass optimisation option; from xray-monolith-bodycam-grass-optimisation-patch cb729db) |
| `gamedata/shaders/r3/deffer_tree_branch_bump-hq_inst.vs` | `4a44ba50859965bc` | PiP Grass Optimization Patch 4.0.0 (TheLostInPlace) (modified); Screen Space Shaders 23 (Ascii1457) (modified); instanced tree twin, new in the bodycam fork (grass optimisation option; from xray-monolith-bodycam-grass-optimisation-patch cb729db) |
| `gamedata/shaders/r3/deffer_tree_branch_flat_inst.vs` | `dc03ef58c5e28a03` | PiP Grass Optimization Patch 4.0.0 (TheLostInPlace) (modified); Screen Space Shaders 23 (Ascii1457) (modified); instanced tree twin, new in the bodycam fork (grass optimisation option; from xray-monolith-bodycam-grass-optimisation-patch cb729db) |
| `gamedata/shaders/r3/reticle_emission_out.h` | `769a3747990b8e04` | Bodycam engine core gamedata, moved to this mod (3DSS / Screen Space Shaders dependent: created only with the 3DSS framework) |
| `gamedata/shaders/r3/scope_color_write.s` | `3c27e44c0498abf6` | Bodycam engine core gamedata, moved to this mod (3DSS / Screen Space Shaders dependent: created only with the 3DSS framework) |
| `gamedata/shaders/r3/scope_custom_depth.h` | `1c8ee3816993ff47` | Bodycam engine core gamedata, moved to this mod (3DSS / Screen Space Shaders dependent: created only with the 3DSS framework) |
| `gamedata/shaders/r3/scope_depth_write.ps` | `255f9ae3b17e63ad` | Bodycam engine core gamedata, moved to this mod (3DSS / Screen Space Shaders dependent: created only with the 3DSS framework) |
| `gamedata/shaders/r3/scope_depth_write.s` | `72d5c1ec8633b704` | Bodycam engine core gamedata, moved to this mod (3DSS / Screen Space Shaders dependent: created only with the 3DSS framework) |
| `gamedata/shaders/r3/scope_glass_ar_coating.h` | `9bc2cbf4d2d946dc` | Bodycam engine core gamedata, moved to this mod (3DSS / Screen Space Shaders dependent: created only with the 3DSS framework) |
| `gamedata/shaders/r3/scope_glass_authoring.h` | `f021929fd866a693` | Bodycam engine core gamedata, moved to this mod (3DSS / Screen Space Shaders dependent: created only with the 3DSS framework) |
| `gamedata/shaders/r3/scope_glass_coating.h` | `9d2d06839b8ab066` | Bodycam engine core gamedata, moved to this mod (3DSS / Screen Space Shaders dependent: created only with the 3DSS framework) |
| `gamedata/shaders/r3/scope_glass_coating_lut.h` | `75af72b8db121978` | Bodycam engine core gamedata, moved to this mod (3DSS / Screen Space Shaders dependent: created only with the 3DSS framework) |
| `gamedata/shaders/r3/scope_glass_display.h` | `0d517b6eaef46c3b` | Bodycam engine core gamedata, moved to this mod (3DSS / Screen Space Shaders dependent: created only with the 3DSS framework) |
| `gamedata/shaders/r3/scope_glass_edge.h` | `df02281c8512be9c` | Bodycam engine core gamedata, moved to this mod (3DSS / Screen Space Shaders dependent: created only with the 3DSS framework) |
| `gamedata/shaders/r3/scope_glass_fallback.ps` | `1ac9f0896f1f22be` | Bodycam engine core gamedata, moved to this mod (3DSS / Screen Space Shaders dependent: created only with the 3DSS framework) |
| `gamedata/shaders/r3/scope_glass_fallback.s` | `97f8a54f615e1cf9` | Bodycam engine core gamedata, moved to this mod (3DSS / Screen Space Shaders dependent: created only with the 3DSS framework) |
| `gamedata/shaders/r3/scope_glass_fallback_emission.ps` | `75e579ce2796b259` | Bodycam engine core gamedata, moved to this mod (3DSS / Screen Space Shaders dependent: created only with the 3DSS framework) |
| `gamedata/shaders/r3/scope_glass_fallback_emission.s` | `3808a04f751742b8` | Bodycam engine core gamedata, moved to this mod (3DSS / Screen Space Shaders dependent: created only with the 3DSS framework) |
| `gamedata/shaders/r3/scope_glass_gamma_environment.h` | `7b6268ffbfee5752` | Bodycam engine core gamedata, moved to this mod (3DSS / Screen Space Shaders dependent: created only with the 3DSS framework) |
| `gamedata/shaders/r3/scope_glass_head.h` | `24783faecda40a43` | Bodycam engine core gamedata, moved to this mod (3DSS / Screen Space Shaders dependent: created only with the 3DSS framework) |
| `gamedata/shaders/r3/scope_glass_live_environment.h` | `b86dca0e9ec14d7a` | Bodycam engine core gamedata, moved to this mod (3DSS / Screen Space Shaders dependent: created only with the 3DSS framework) |
| `gamedata/shaders/r3/scope_glass_material_payload.h` | `af4d738cf4bdf0c5` | Bodycam engine core gamedata, moved to this mod (3DSS / Screen Space Shaders dependent: created only with the 3DSS framework) |
| `gamedata/shaders/r3/scope_glass_nvg_focus.h` | `0c50df7a31e6a325` | Bodycam engine core gamedata, moved to this mod (3DSS / Screen Space Shaders dependent: created only with the 3DSS framework) |
| `gamedata/shaders/r3/scope_glass_shading.h` | `1a7cb7302cab99d1` | Bodycam engine core gamedata, moved to this mod (3DSS / Screen Space Shaders dependent: created only with the 3DSS framework) |
| `gamedata/shaders/r3/scope_glass_source_profile.h` | `26af7e89242caf30` | Bodycam engine core gamedata, moved to this mod (3DSS / Screen Space Shaders dependent: created only with the 3DSS framework) |
| `gamedata/shaders/r3/scope_glass_stack.h` | `84d2f82ee1fcab33` | Bodycam engine core gamedata, moved to this mod (3DSS / Screen Space Shaders dependent: created only with the 3DSS framework) |
| `gamedata/shaders/r3/scope_glass_surface_normal.h` | `7db729e1d1561ba1` | Bodycam engine core gamedata, moved to this mod (3DSS / Screen Space Shaders dependent: created only with the 3DSS framework) |
| `gamedata/shaders/r3/scope_reference_brdf.h` | `b3db960a3cd7397c` | Bodycam engine core gamedata, moved to this mod (3DSS / Screen Space Shaders dependent: created only with the 3DSS framework) |
| `gamedata/shaders/r3/scope_reference_capture_light.ps` | `6398066cd478240d` | Bodycam engine core gamedata, moved to this mod (3DSS / Screen Space Shaders dependent: created only with the 3DSS framework) |
| `gamedata/shaders/r3/scope_reference_capture_light.s` | `f95cf012a2fa384a` | Bodycam engine core gamedata, moved to this mod (3DSS / Screen Space Shaders dependent: created only with the 3DSS framework) |
| `gamedata/shaders/r3/scope_reference_fog.ps` | `f89fac5cd856a9aa` | Bodycam engine core gamedata, moved to this mod (3DSS / Screen Space Shaders dependent: created only with the 3DSS framework) |
| `gamedata/shaders/r3/scope_reference_fog.s` | `f594648db9b73a98` | Bodycam engine core gamedata, moved to this mod (3DSS / Screen Space Shaders dependent: created only with the 3DSS framework) |
| `gamedata/shaders/r3/scope_reference_fog_blur.ps` | `7e94ec9cae24c9bf` | Bodycam engine core gamedata, moved to this mod (3DSS / Screen Space Shaders dependent: created only with the 3DSS framework) |
| `gamedata/shaders/r3/scope_reference_fog_blur.s` | `e7f49ef15104e681` | Bodycam engine core gamedata, moved to this mod (3DSS / Screen Space Shaders dependent: created only with the 3DSS framework) |
| `gamedata/shaders/r3/scope_reference_glass.h` | `9bef679a174acf36` | Bodycam engine core gamedata, moved to this mod (3DSS / Screen Space Shaders dependent: created only with the 3DSS framework) |
| `gamedata/shaders/r3/scope_reference_glass_direct.h` | `663cb2dfb17be85e` | Bodycam engine core gamedata, moved to this mod (3DSS / Screen Space Shaders dependent: created only with the 3DSS framework) |
| `gamedata/shaders/r3/scope_reference_glass_lighting.h` | `148d2de4f4cad880` | Bodycam engine core gamedata, moved to this mod (3DSS / Screen Space Shaders dependent: created only with the 3DSS framework) |
| `gamedata/shaders/r3/scope_reference_glass_lights.h` | `6ac1108521e0e7f9` | Bodycam engine core gamedata, moved to this mod (3DSS / Screen Space Shaders dependent: created only with the 3DSS framework) |
| `gamedata/shaders/r3/scope_reference_glyph.ps` | `0ed03f2010f95b77` | Bodycam engine core gamedata, moved to this mod (3DSS / Screen Space Shaders dependent: created only with the 3DSS framework) |
| `gamedata/shaders/r3/scope_reference_glyph.s` | `d948c2052e43a7f0` | Bodycam engine core gamedata, moved to this mod (3DSS / Screen Space Shaders dependent: created only with the 3DSS framework) |
| `gamedata/shaders/r3/scope_reference_glyph.vs` | `45c519c5372e1846` | Bodycam engine core gamedata, moved to this mod (3DSS / Screen Space Shaders dependent: created only with the 3DSS framework) |
| `gamedata/shaders/r3/scope_reference_mesh.s` | `d7238f94cecc63ba` | Bodycam engine core gamedata, moved to this mod (3DSS / Screen Space Shaders dependent: created only with the 3DSS framework) |
| `gamedata/shaders/r3/scope_reference_mesh.vs` | `a775206574db14f3` | Bodycam engine core gamedata, moved to this mod (3DSS / Screen Space Shaders dependent: created only with the 3DSS framework) |
| `gamedata/shaders/r3/scope_reference_physical_glass.h` | `227662ac7cb6745c` | Bodycam engine core gamedata, moved to this mod (3DSS / Screen Space Shaders dependent: created only with the 3DSS framework) |
| `gamedata/shaders/r3/scope_reference_reticle.ps` | `f04a14019220cac7` | Bodycam engine core gamedata, moved to this mod (3DSS / Screen Space Shaders dependent: created only with the 3DSS framework) |
| `gamedata/shaders/r3/scope_reference_reticle.s` | `1bfcd4af9307328a` | Bodycam engine core gamedata, moved to this mod (3DSS / Screen Space Shaders dependent: created only with the 3DSS framework) |
| `gamedata/shaders/r3/scope_reference_reticle_deferred.ps` | `0f8d113785443033` | Bodycam engine core gamedata, moved to this mod (3DSS / Screen Space Shaders dependent: created only with the 3DSS framework) |
| `gamedata/shaders/r3/scope_reference_reticle_deferred.s` | `6beddb3ee986c46b` | Bodycam engine core gamedata, moved to this mod (3DSS / Screen Space Shaders dependent: created only with the 3DSS framework) |
| `gamedata/shaders/r3/scope_reference_reticle_deferred_emission.ps` | `a329bd6e17755c28` | Bodycam engine core gamedata, moved to this mod (3DSS / Screen Space Shaders dependent: created only with the 3DSS framework) |
| `gamedata/shaders/r3/scope_reference_reticle_deferred_emission.s` | `f42fcfb33349272f` | Bodycam engine core gamedata, moved to this mod (3DSS / Screen Space Shaders dependent: created only with the 3DSS framework) |
| `gamedata/shaders/r3/scope_reference_reticle_emission.ps` | `feb1c1225c89d3b6` | Bodycam engine core gamedata, moved to this mod (3DSS / Screen Space Shaders dependent: created only with the 3DSS framework) |
| `gamedata/shaders/r3/scope_reference_reticle_emission.s` | `187ef7a63349cd05` | Bodycam engine core gamedata, moved to this mod (3DSS / Screen Space Shaders dependent: created only with the 3DSS framework) |
| `gamedata/shaders/r3/scope_reference_tonemap.ps` | `1fd509dbdf6812cc` | Bodycam engine core gamedata, moved to this mod (3DSS / Screen Space Shaders dependent: created only with the 3DSS framework) |
| `gamedata/shaders/r3/scope_reference_tonemap.s` | `ab0023d0e5ea3093` | Bodycam engine core gamedata, moved to this mod (3DSS / Screen Space Shaders dependent: created only with the 3DSS framework) |
| `gamedata/shaders/r3/scope_reference_weapon_dof.ps` | `07c367f990929ead` | Bodycam engine core gamedata, moved to this mod (3DSS / Screen Space Shaders dependent: created only with the 3DSS framework) |
| `gamedata/shaders/r3/scope_reference_weapon_dof.s` | `ba0920ca8c31a63a` | Bodycam engine core gamedata, moved to this mod (3DSS / Screen Space Shaders dependent: created only with the 3DSS framework) |
| `gamedata/shaders/r3/scope_reticle_emission.ps` | `24c47bf61532f649` | Bodycam engine core gamedata, moved to this mod (3DSS / Screen Space Shaders dependent: created only with the 3DSS framework) |
| `gamedata/shaders/r3/scope_reticle_emission.s` | `4c2f23b1579c16fb` | Bodycam engine core gamedata, moved to this mod (3DSS / Screen Space Shaders dependent: created only with the 3DSS framework) |
| `gamedata/shaders/r3/scope_textures.s` | `cb9536c1692414c4` | Bodycam engine core gamedata, moved to this mod (3DSS / Screen Space Shaders dependent: created only with the 3DSS framework) |
| `gamedata/shaders/r3/scope_vertex.vs` | `c5bc9a4017d5adc5` | Bodycam engine core gamedata, moved to this mod (3DSS / Screen Space Shaders dependent: created only with the 3DSS framework) |
| `gamedata/shaders/r3/svp_distort_stamp.ps` | `11054c9c9f265619` | Bodycam engine core gamedata, moved to this mod (3DSS / Screen Space Shaders dependent: created only with the 3DSS framework) |
| `gamedata/shaders/r3/svp_distort_stamp.s` | `4b86cdfd3cab3450` | Bodycam engine core gamedata, moved to this mod (3DSS / Screen Space Shaders dependent: created only with the 3DSS framework) |
| `gamedata/shaders/r3/svp_hooks_image.h` | `34dfd7fa0f560fb0` | Bodycam engine core gamedata, moved to this mod (3DSS / Screen Space Shaders dependent: created only with the 3DSS framework) |
| `gamedata/shaders/r3/svp_hooks_inside.h` | `d5cb4adff1c85346` | Bodycam engine core gamedata, moved to this mod (3DSS / Screen Space Shaders dependent: created only with the 3DSS framework) |
| `gamedata/shaders/r3/svp_hooks_lens.h` | `97092c546bb2ef5c` | Bodycam engine core gamedata, moved to this mod (3DSS / Screen Space Shaders dependent: created only with the 3DSS framework) |
| `gamedata/shaders/r3/svp_hooks_reticle.h` | `28fd9d60ecae4995` | Bodycam engine core gamedata, moved to this mod (3DSS / Screen Space Shaders dependent: created only with the 3DSS framework) |
| `gamedata/shaders/r3/svp_lens_environment.h` | `7918344bacb49a30` | Bodycam engine core gamedata, moved to this mod (3DSS / Screen Space Shaders dependent: created only with the 3DSS framework) |
| `gamedata/shaders/r3/svp_lens_optics.h` | `029f7059d997ef67` | Bodycam engine core gamedata, moved to this mod (3DSS / Screen Space Shaders dependent: created only with the 3DSS framework) |
| `gamedata/shaders/r3/svp_lens_stencil.ps` | `87386b12695ad656` | Bodycam engine core gamedata, moved to this mod (3DSS / Screen Space Shaders dependent: created only with the 3DSS framework) |
| `gamedata/shaders/r3/svp_lens_stencil.s` | `b2afd32b09c5593c` | Bodycam engine core gamedata, moved to this mod (3DSS / Screen Space Shaders dependent: created only with the 3DSS framework) |
| `gamedata/shaders/r3/svp_lens_stencil_glass.ps` | `80189dfec9920e74` | Bodycam engine core gamedata, moved to this mod (3DSS / Screen Space Shaders dependent: created only with the 3DSS framework) |
| `gamedata/shaders/r3/svp_lens_stencil_glass.s` | `3a284d515a67ada8` | Bodycam engine core gamedata, moved to this mod (3DSS / Screen Space Shaders dependent: created only with the 3DSS framework) |
| `gamedata/shaders/r3/svp_taa_stamp.ps` | `3c1716bfd2774864` | Bodycam engine core gamedata, moved to this mod (3DSS / Screen Space Shaders dependent: created only with the 3DSS framework) |
| `gamedata/shaders/r3/svp_taa_stamp.s` | `419086ce3f24c3a6` | Bodycam engine core gamedata, moved to this mod (3DSS / Screen Space Shaders dependent: created only with the 3DSS framework) |
| `gamedata/textures/wpn/scope_utility/inside_blurred.dds` | `25b8a29a5c8e5f78` | Bodycam engine core gamedata, moved to this mod (blurred 3DSS scope interior for scope_textures.s and models_scope_reticle.s) |
| `gamedata/configs/mod_pip_hybrid_optics_gamma_patch.ltx` | `7c522ee10765dba3` | Bodycam engine core gamedata, moved to this mod (3DSS for GAMMA magnifier sections; DLTX rows of the core pip_hybrid_optics.ltx) |

## Realistic gun smokes

Installer option. `tools/gun_smoke_density.py` generates the density texture; the lighting checks are in
`tools/tests/`.

| File | SHA256 (16) | Origin |
| --- | --- | --- |
| `gamedata/scripts/bodycam_gun_smoke.script` | `ff7bae2b44fe7d9c` | new in the bodycam fork |
| `gamedata/shaders/r3/bodycam_gun_smoke.ps` | `3a4deb8191531452` | new in the bodycam fork |
| `gamedata/shaders/r3/bodycam_gun_smoke.vs` | `6b8f57ae82444ac1` | new in the bodycam fork |
| `gamedata/shaders/r3/bodycam_gun_smoke.s` | `035fa579665ac9d4` | new in the bodycam fork |
| `gamedata/textures/bodycam/gun_smoke_density.dds` | `c773e089d69c6970` | new in the bodycam fork |
| `gamedata/particles/bodycam/muzzle_puff.pe` | `1f3fd0163d6f633a` | new in the bodycam fork |
| `gamedata/particles/bodycam/muzzle_puff_suppressed.pe` | `105193c0109209a5` | new in the bodycam fork |
| `gamedata/particles/bodycam/port_wisp.pe` | `97cdbeaf1cb9f197` | new in the bodycam fork |
