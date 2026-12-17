#ifndef GAME_API_H
#define GAME_API_H

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"

/* actor/movement_collision_probes */
void ActorFx_Update_0001(void * p1, f32 p2, f32 p3);
s32 ActorFx_Update_0002(void * p1, f32 p2, f32 p3, f32 p4, void * p5);
s32 ActorFx_Update_0003(void * p1, void * p2);
s32 ActorFx_Update_0004(void * p1, f32 p2, f32 p3, f32 p4, void * p5);
void ActorFx_Update_0005(void * p1);
void * ActorFx_Update_0006(void * p1, void * p2);
f32 ActorFx_Update_0007(void * p1, f32 p2, f32 p3);
void * ActorFx_Update_0008(void * p1, void * p2, f32 p3);
f32 ActorFx_Update_0009(void * p1, f32 p2, f32 p3, f32 p4, f32 p5);
f32 ActorFx_Update_0010(void * p1, f32 p2, f32 p3, f32 p4, f32 p5);
s32 ActorFx_Update_0011(void * p1, void * p2, void * p3, void * p4);
s32 ActorFx_Update_0012(void * p1, void * p2, void * p3, void * p4);

/* actor/surface_poly_orientation */
s32 ActorFx_Update_0013(void * p1, s32 p2);
s32 ActorFx_Update_0014(void * p1, s32 p2);
s32 ActorFx_Update_0015(s32 p1, s32 p2, s32 p3);
s32 ActorFx_Update_0016(void * p1);
f32 ActorFx_Update_0017(void * p1);
void * ActorFx_Update_0018(void * p1, f32 p2, f32 p3, f32 p4);
f32 ActorFx_Update_0019(void * p1, void * p2);
s32 ActorFx_Update_0020(s32 p1, s32 p2, s32 p3);
void ActorFx_Calc_0021(void * p1, s32 p2, void * p3);
void ActorFx_Calc_0022(void * p1);
void ActorFx_Get_0023(void * p1, void * p2, void * p3, s32 p4, void * p5, s32 p6);
s32 ActorFx_Calc_0024(void * p1, f32 p2, f32 p3);
s32 ActorFx_Update_0025(void * p1, void * p2);

/* actor/floor_ceiling_normals */
s32 ActorFx_Update_0026(void * p1, s32 p2);
f32 ActorFx_Update_0027(void * p1, f32 p2, f32 p3);
void * ActorFx_Update_0028(void * p1, void * p2);
void * ActorFx_Update_0029(void * p1);
void * ActorFx_Update_0030(void * p1);
s32 ActorFx_Update_0031(void * p1, void * p2, void * p3, void * p4);
f32 ActorFx_Update_0032(void * p1, s32 p2);
s32 ActorFx_Update_0033(s32 p1, s32 p2, s32 p3);
f32 ActorFx_Update_0034(void * p1);
void ActorFx_Update_0035(void * p1);
void ActorFx_Update_0036(void * p1);
void ActorFx_Update_0037(void * p1);
void ActorFx_Update_0038(void * p1);
void ActorFx_Update_0039(void * p1);
void ActorFx_Update_0040(void * p1);
void ActorFx_Update_0041(void * p1);

/* actor/nav_poly_flood_fill */
void ActorFx_Update_0042(s32 p1);
void ActorFx_Update_0043(s32 p1);
f32 ActorFx_Update_0044(void * p1, f32 p2);
void ActorFx_Update_0045(void * p1, u16 p2);
void ActorFx_Update_0046(void * p1, u16 p2);
void ActorFx_Update_0047(void * p1, u16 p2);
void ActorFx_Update_0048(void * p1, f32 p2, s32 p3);
void ActorFx_Update_0049(void * p1, void * p2);
void ActorFx_Update_0050(void * p1);
void * ActorFx_Update_0051(s32 p1);
void * ActorFx_Update_0052(s32 p1);
void * ActorFx_Update_0053(s32 p1);
void * ActorFx_Update_0054(s32 p1);
void * ActorFx_Update_0055(s32 p1);
void * ActorFx_Update_0056(s32 p1);
void * ActorFx_Update_0057(s32 p1);

/* actor/nav_bounds_material_pools */
void ActorFx_Update_0058(void * p1, s32 p2, void * p3);
void ActorFx_Calc_0059(void * p1, s32 p2, void * p3);
void ActorFx_Update_0060(void * p1, u16 p2);
void ActorFx_Update_0061(void * p1);
s32 ActorFx_Update_0062(void * p1);
void ActorFx_Update_0063(void * p1, void * p2);
f32 ActorFx_Update_0064(s32 p1);
u16 ActorFx_Get_0065(f32 p1);
f32 ActorFx_Calc_0066(s32 p1);
void ActorFx_Get_0067(void * p1);
void ActorFx_Get_0068(void * p1, void * p2);
void ActorFx_Get_0069(void * p1, void * p2);
void ActorFx_Get_0070(void * p1, void * p2, s32 p3, s32 p4);
s32 ActorFx_Get_0071(s32 p1);
void ActorFx_Get_0072(void * p1, void * p2);
s16 ActorFx_Update_0073(void * p1, s32 p2);

/* actor/weighted_effect_dispatch */
void ActorFx_Stub_0074(void * p1);
s32 ActorFx_Get_0075(void * p1, s16 p2, s16 p3);
s16 ActorFx_Update_0076(void * p1);
s32 ActorFx_Update_0077(void * p1, s32 p2, void * p3, void * p4, void * p5);
void ActorFx_Update_0078(void * p1);
void SwarmActor_DispatchEffectPrimary(const SwarmActorInstance *actor, u32 flags, u32 extra_param);
void SwarmActor_DispatchEffectSecondary(void *target, u32 flags, u32 extra_param);
void ActorFx_Update_0079(void * p1);
void ActorFx_Get_0080(void * p1);
void ActorFx_Update_0081(void * p1);
void ActorFx_Update_0082(s32 p1, void * p2, void * p3);
void ActorFx_Update_0083(s32 p1);
void ActorFx_Update_0084(void * p1, void * p2, void * p3);
void ActorFx_Update_0085(void * p1, void * p2, void * p3);
void ActorFx_Update_0086(void * p1, void * p2, void * p3);
void ActorFx_Update_0087(void * p1);

/* actor/scene_effect_callbacks */
void ActorFx_Update_0088(void * p1);
void ActorFx_Update_0089(void * p1, void * p2, void * p3);
void ActorFx_Update_0090(void * p1);
void ActorFx_Get_0091(void * p1);
void ActorFx_Get_0092(void * p1);
void ActorFx_Calc_0093(void * p1, void * p2, void * p3);
void ActorFx_Update_0094(void * p1, s32 p2, s32 p3, s32 p4, s32 p5, s32 p6, s32 p7);
s32 ActorFx_Update_0095(void * p1, s32 p2);
f32 ActorFx_Update_0096(void * p1, f32 p2, f32 p3, f32 p4);
void ActorFx_Update_0097(void * p1, void * p2, s32 p3, s32 p4, s32 p5, f32 p6, f32 p7, void * p8);
void ActorFx_Stub_0098(void * p1, s32 p2);
s32 ActorFx_Update_0099(s32 p1);
f32 ActorFx_Update_0100(void * p1, f32 p2, f32 p3, f32 p4);
void ActorFx_Update_0101(void * p1, void * p2, s32 p3);
s32 ActorFx_Update_0102(s32 p1, void * p2, s32 p3, s32 p4, s32 p5, f32 p6, f32 p7, s32 p8);
void ActorFx_Update_0103(void * p1);

/* actor/effect_pool_teardown */
void ActorFx_Update_0104(void * p1);
void ActorFx_Step_0105(void * p1, s32 p2);
s32 ActorFx_Update_0106(void * p1);
f32 ActorFx_Calc_0107(void * p1);
s32 ActorFx_Get_0108(s32 p1);
s32 ActorFx_Dispatch_0109(s32 p1);

/* actor/weapon_preview_killfeed */
void ActorState_Update_0001(void * p1, void * p2);
void ActorState_Update_0002(void * p1);
void ActorState_Update_0003(void * p1, void * p2, void * p3);
void ActorState_Update_0004(void * p1, void * p2);
void ActorState_Update_0005(void * p1, s32 p2, void * p3);
void ActorState_Update_0006(void * p1);
s32 ActorState_Get_0007(s16 p1, s32 p2);

/* actor/weapon_firing_loadout */
void ActorState_Update_0008(void * p1, s32 p2);
void ActorState_Update_0009(void * p1);
void ActorState_Update_0010(void * p1, s32 p2, s32 p3, s32 p4);
void ActorState_Update_0011(void * p1, s32 p2, s32 p3, s32 p4);
void ActorState_Update_0012(void * p1, void * p2, s32 p3, s32 p4, s32 p5);
void ActorState_Update_0013(void * p1, s32 p2);
void ActorState_Update_0014(void * p1, void * p2);
s32 ActorState_Dispatch_0015(void * p1, void * p2);

/* actor/auto_aim_reticle */
void *ActorState_Update_0016(void * p1, void * p2, void * p3, void * p4);
void ActorState_Update_0017(void * p1);
void ActorState_Update_0018(void * p1, void * p2);

/* actor/headlamp_weapon_wheel */
void ActorState_Update_0019(void * p1);
void ActorState_Update_0020(void * p1, void * p2, s32 p3, void * p4);
void ActorState_Update_0021(void * p1, void * p2, void * p3);
void ActorState_Update_0022(void * p1, void * p2);
void ActorState_Update_0023(void * p1, void * p2, s32 p3);
void ActorState_Update_0024(void * p1, s32 p2, void * p3, s32 p4, void * p5);
void ActorState_Update_0025(void * p1, s32 p2, void * p3);
void ActorState_Update_0026(void * p1, void * p2);

/* actor/player_hud_radar_bars */
void ActorState_Update_0027(void * p1, void * p2, f32 p3, f32 p4);
void ActorState_Update_0028(void * p1, void * p2);
void ActorState_Update_0029(void * p1, void * p2);
void ActorState_Update_0030(void * p1);

/* actor/player_state_machine */
void ActorState_Update_0031(void * p1);
s32 SwarmActor_SetState(SwarmActorInstance *actor, s32 transition_param, s32 new_state);
s32 ActorState_Update_0032(void * p1, void * p2);

/* actor/mount_exit_knockback */
void ActorState_Update_0033(void * p1, s32 p2);
s32 ActorState_Update_0034(void * p1, void * p2);
void ActorState_Update_0035(void * p1, void * p2, void * p3);
void ActorState_Update_0036(void * p1, void * p2, void * p3);

/* actor/swim_bob_locomotion */
void ActorSlot_Update_0001(void * p1, void * p2, void * p3);
void ActorSlot_Update_0002(void * p1, void * p2);
void ActorSlot_Update_0003(void * p1, void * p2);
void ActorSlot_Update_0004(void * p1, void * p2);
void ActorSlot_Update_0005(void * p1, void * p2);
void ActorSlot_Update_0006(void * p1, void * p2);
void ActorSlot_Update_0007(void * p1, void * p2);

/* actor/climb_jump_locomotion */
void ActorSlot_Update_0008(void * p1, void * p2);
void ActorSlot_Update_0009(void * p1, void * p2);
void ActorSlot_Update_0010(void * p1, void * p2);
void ActorSlot_Update_0011(void * p1, s32 p2);
void ActorSlot_Update_0012(void * p1, void * p2);
void ActorSlot_Update_0013(void * p1, void * p2);

/* actor/mount_lifecycle_scoring */
void ActorSlot_Update_0014(void * p1, s32 p2);
void ActorSlot_Update_0015(void * p1);
void ActorSlot_Update_0016(void * p1);
s32 ActorSlot_Update_0017(void * p1, s32 p2);
void ActorSlot_Update_0018(void * p1, void * p2);
void ActorSlot_Update_0019(void * p1, s32 p2);
void ActorSlot_Update_0020(void * p1);
void ActorSlot_Update_0021(void * p1);
void ActorSlot_Update_0022(void * p1);
void ActorSlot_Update_0023(void * p1);

/* actor/slot_spatial_queries */
void ActorSlot_Update_0024(void * p1, void * p2);
void ActorSlot_Update_0025(void * p1, void * p2);
void ActorSlot_Update_0026(void * p1, void * p2);
void ActorSlot_Update_0027(void * p1, s32 p2);
void ActorSlot_Update_0028(void * p1, void * p2);
void ActorSlot_Update_0029(void * p1, void * p2);
void *SwarmEntitySlot_GetFirstEntity(const SwarmEntitySlot *slot);
void * ActorSlot_Get_0030(void * p1);
void * ActorSlot_Calc_0031(void * p1, f32 p2, f32 p3, f32 p4);
void * ActorSlot_Calc_0032(void * p1, f32 p2, f32 p3, f32 p4, void * p5);
s32 ActorSlot_Get_0033(void * p1, void * p2);
void * ActorSlot_Get_0034(void * p1, s32 p2);
s32 ActorSlot_Get_0035(void * p1);
void ActorSlot_Update_0036(void * p1);
void ActorSlot_Update_0037(void * p1, s32 p2, s32 p3, s32 p4);
void ActorSlot_Update_0038(void * p1);

/* actor/slot_checkpoint_sync */
void ActorSlot_Update_0039(void * p1, void * p2);
void ActorSlot_Update_0040(void * p1);
void ActorSlot_Get_0041(void * p1);
void ActorSlot_Get_0042(void * p1);
void ActorSlot_Update_0043(void * p1, s32 p2);
void ActorSlot_Update_0044(void * p1);
s32 ActorSlot_Get_0045(void * p1);
s32 ActorSlot_Get_0046(void * p1);
s32 ActorSlot_Get_0047(void * p1);
s32 ActorSlot_Get_0048(void * p1, s8 p2);
void ActorSlot_Update_0049(void * p1);
void ActorSlot_Update_0050(void * p1, s32 p2);
void ActorSlot_Update_0051(void * p1);
void ActorSlot_Update_0052(void * p1);
void ActorSlot_Update_0053(void * p1);
f32 ActorSlot_Calc_0054(void * p1);

/* actor/slot_ammo_health_queries */
s32 ActorSlot_Get_0055(s32 p1);
s32 ActorSlot_Get_0056(void * p1);
void ActorSlot_Get_0057(void * p1, s32 p2);
s32 ActorSlot_Update_0058(void * p1, s32 p2);
s32 ActorSlot_Get_0059(void * p1);
s32 ActorSlot_Get_0060(void * p1, s32 p2, s32 p3);
s32 ActorSlot_Get_0061(s32 p1, s32 p2, s32 p3);
s32 ActorSlot_Update_0062(void * p1, s32 p2);
s32 ActorSlot_Stub_0063(void * p1);
f32 ActorSlot_Calc_0064(void * p1);
f32 ActorSlot_Update_0065(void * p1);
s32 ActorSlot_Update_0066(void * p1, void * p2);
void ActorSlot_Update_0067(void * p1, s32 p2);
void ActorSlot_Update_0068(void * p1);
void ActorSlot_Update_0069(void * p1, s32 p2);
void ActorSlot_Update_0070(void * p1);

/* actor/slot_hazard_render_ticks */
void ActorSlot_Update_0071(void * p1, void * p2);
void ActorSlot_Update_0072(void * p1);
void ActorSlot_Update_0073(void * p1);
s32 ActorSlot_Get_0074(void);
s32 ActorSlot_Get_0075(s32 p1);
s32 ActorSlot_Get_0076(void * p1);
s32 ActorSlot_Get_0077(void * p1);
void ActorSlot_Update_0078(void * p1);
void ActorSlot_Update_0079(void * p1);
void ActorSlot_Update_0080(void * p1, s32 p2);
void ActorSlot_Update_0081(void * p1, void * p2, void * p3);
void ActorSlot_Update_0082(void * p1, void * p2);
s32 ActorSlot_Get_0083(void * p1);
void ActorSlot_Update_0084(void * p1, void * p2);
void ActorSlot_Update_0085(void * p1, s32 p2);
void ActorSlot_Update_0086(void * p1, void * p2, void * p3);

/* actor/slot_item_wheel_setup */
void ActorSlot_Calc_0087(void * p1);
void ActorSlot_Stub_0088(void);
void ActorSlot_Update_0089(void);
void ActorSlot_Update_0090(void);
s32 ActorSlot_Get_0091(void * p1);
void ActorSlot_Update_0092(void * p1, void * p2);
void ActorSlot_Update_0093(void * p1);
s32 ActorSlot_Update_0094(void * p1, s32 p2);
s32 ActorSlot_Get_0095(s32 p1, s32 p2);
void ActorSlot_Get_0096(void * p1);
void ActorSlot_Update_0097(void * p1);
s32 ActorSlot_Get_0098(void * p1);
s32 ActorSlot_Update_0099(void * p1);
void ActorSlot_Calc_0100(void * p1);
void ActorSlot_Update_0101(s32 p1, s32 p2, s32 p3);
void ActorSlot_Update_0102(void * p1, s32 p2, void * p3);

/* actor/slot_selector_wheel */
s32 ActorSlot_Calc_0103(void * p1);
s32 ActorSlot_Get_0104(void * p1, void * p2);
s32 ActorSlot_Get_0105(void * p1, void * p2);
void ActorSlot_Update_0106(void * p1, s32 p2, s32 p3, void * p4);
void ActorSlot_Get_0107(void * p1);
void ActorSlot_Update_0108(void * p1);
void ActorSlot_Update_0109(void * p1);
void ActorSlot_Get_0110(void * p1);
void ActorSlot_Get_0111(void * p1);
void ActorSlot_Update_0112(void);
void ActorSlot_Update_0113(void * p1, void * p2, void * p3);
void ActorSlot_Update_0114(void * p1, void * p2, void * p3);
void ActorSlot_Get_0115(void * p1, void * p2, void * p3);
void ActorSlot_Get_0116(void * p1, void * p2, void * p3);
void ActorSlot_Update_0117(void);
void ActorSlot_Update_0118(void * p1, s32 p2);

/* actor/slot_transition_view_cfg */
void ActorSlot_Calc_0119(void * p1);
s32 ActorSlot_Update_0120(void * p1, void * p2);
s32 ActorSlot_Update_0121(void * p1, void * p2);
s32 ActorSlot_Update_0122(void * p1, void * p2);
s32 ActorSlot_Update_0123(void * p1, s32 p2);
s32 ActorSlot_Get_0124(void);
void ActorSlot_Stub_0125(void * p1);
void ActorSlot_Update_0126(void * p1);
void ActorSlot_Step_0127(void * p1, void * p2);
void ActorSlot_Update_0128(void * p1, void * p2);
void ActorSlot_Stub_0129(void);
void ActorSlot_Update_0130(void * p1, void * p2);
void ActorSlot_Update_0131(void * p1, void * p2);
void ActorSlot_Calc_0132(void * p1, void * p2);
void ActorSlot_Update_0133(void * p1, void * p2);
void ActorSlot_Update_0134(void * p1, void * p2);

/* actor/slot_surface_damping */
void ActorSlot_Update_0135(void * p1, void * p2);
void ActorSlot_Update_0136(void * p1, void * p2);
void ActorSlot_Calc_0137(void * p1, void * p2);
void ActorSlot_Update_0138(void * p1, void * p2);

/* ai/hud_font_glyph_blitting */
void Ai_Update_0001(void);
void Ai_Calc_0002(s32 p1, f32 p2, f32 p3, s32 p4, f32 p5);
s32 Ai_Dispatch_0003(s32 p1, f32 p2, f32 p3, f32 p4, s32 p5, s32 p6, s32 p7, s32 p8, s32 p9);
void Ai_Update_0004(s32 p1, s32 p2, s32 p3, s32 p4, s32 p5, s32 p6, f32 p7, f32 p8);
void Ai_Update_0005(s32 p1);
void Ai_Update_0006(s32 p1);
void Ai_Get_0007(s32 p1, s32 p2, s32 p3, s32 p4, s32 p5, s32 p6);

/* ai/rdp_sprite_blitting */
void Ai_Calc_0008(s32 p1, s32 p2, f32 p3, f32 p4, s32 p5, s32 p6, f32 p7, f32 p8);
void Ai_Get_0009(s32 p1, s32 p2, s32 p3, s32 p4, s32 p5, s32 p6, s32 p7, s32 p8);
void Ai_Get_0010(s32 p1, s32 p2, s32 p3, s32 p4, s32 p5, s32 p6, s32 p7, s32 p8);
void Ai_Get_0011(s32 p1, s32 p2, s32 p3, s32 p4, s32 p5);
void Ai_Calc_0012(s32 p1, f32 p2, f32 p3, s32 p4, s32 p5, f32 p6, f32 p7);

/* ai/tiled_sprite_overlay */
void Ai_Update_0013(void * p1, s32 p2, s16 p3, s16 p4, f32 p5, f32 p6, s32 p7);
void Ai_Get_0014(void * p1, s16 p2, s16 p3);
void Ai_Update_0015(void * p1, void * p2);
void Ai_Update_0016(void * p1, s32 p2, s32 p3);
void Ai_Update_0017(void * p1, s32 p2, s32 p3);
void Ai_Stub_0018(void * p1, s32 p2);
void Ai_Stub_0019(void * p1, s32 p2);
void Ai_Stub_0020(void * p1);
void Ai_Stub_0021(void * p1);
void Ai_Stub_0022(void);
s32 Ai_Update_0023(s32 p1);
void Ai_Get_0024(void * p1, s32 p2, void * p3, void * p4);
void Ai_Update_0025(s32 p1, s32 p2, void * p3, void * p4);
s16 Ai_Update_0026(s32 p1);
void Ai_Update_0027(void);
void Ai_Get_0028(s32 p1, s32 p2, s32 p3, s32 p4, u8 p5, u8 p6, u8 p7, u8 p8);

/* ai/hud_text_layout_sprites */
void Ai_Get_0029(s32 p1, s32 p2, s32 p3, s32 p4, s32 p5, s32 p6);
void Ai_Get_0030(f32 p1, f32 p2);
s32 Ai_Update_0031(void);
void Ai_Calc_0032(s32 p1, f32 p2, f32 p3, s32 p4, f32 p5);
void Ai_Update_0033(s32 p1, s32 p2, s32 p3, s32 p4, s32 p5, s32 p6, s32 p7, s32 p8, s32 p9);
s32 Ai_Update_0034(s32 p1, s32 p2, s16 p3, s16 p4, f32 p5, f32 p6, s32 p7);
void Ai_Update_0035(void);
s32 Ai_Get_0036(void);
void Ai_Update_0037(void * p1, s32 p2, s16 p3);
void Ai_Update_0038(void * p1, f32 p2, f32 p3, f32 p4, f32 p5);
void Ai_Update_0039(void * p1, s32 p2, s16 p3);
void Ai_Update_0040(void * p1, f32 p2, f32 p3, f32 p4, f32 p5);
void Ai_Get_0041(void * p1, const void * p2, s32 p3, void * p4);
s32 Ai_Get_0042(s32 p1);
s32 Ai_Update_0043(s32 p1, s32 p2, f32 p3);
void Ai_Get_0044(void * p1, s32 p2);

/* ai/demo_playback_camera_shake */
void Ai_Update_0045(void);
u32 SwarmSubsystem_GetActiveValue(void);
void Ai_Update_0046(void);
void Ai_Update_0047(void * p1);
s32 Ai_Get_0048(void);
void Ai_Get_0049(void * p1);
s32 Ai_Update_0050(void * p1);
void Ai_Update_0051(void * p1, f32 p2, f32 p3, f32 p4, void * p5);
void Ai_Update_0052(void * p1);
void Ai_Calc_0053(void * p1);
void Ai_Update_0054(void * p1);
s32 Ai_Dispatch_0055(void * p1);

/* ai/camera_pose_projection */
void Ai_Update_0056(void * p1);

/* ai/camera_rsp_rdp_pass */
void Ai_Update_0057(void * p1);

/* ai/boss_meter_steering */
void SwarmAi_Update_0001(void * p1, void * p2);
void SwarmAi_Update_0002(void * p1, void * p2);
void SwarmAi_Update_0003(void * p1, void * p2);
void SwarmAi_Update_0004(void *actor, void *ai_state);
void SwarmAi_Update_0005(void *actor, void *ai_state);
void SwarmAi_Update_0006(void * p1, void * p2);
void SwarmAi_Stub_0007(void);
void SwarmAi_Get_0008(void);
void SwarmAi_Update_0009(void *actor, void *ai_state);
void SwarmAi_Update_0010(void *actor, void *ai_state);
void SwarmAi_Update_0011(void *actor, void *ai_state);
void SwarmAi_Update_0012(void *actor, void *ai_state);
void SwarmAi_Update_0013(void * p1, void * p2);
void SwarmAi_Update_0014(void * p1, void * p2);
void SwarmAi_Update_0015(void * p1, void * p2);
void SwarmAi_Update_0016(void * p1, void * p2);

/* ai/boss_waypoint_alignment */
f32 SwarmAi_Calc_0017(void);
void SwarmAi_Update_0018(void * p1, void * p2);
void SwarmAi_Update_0019(void * p1);
void SwarmAi_Update_0020(void * p1);
void SwarmAi_Update_0021(void * p1);
void SwarmAi_Stub_0022(void);
void SwarmAi_Update_0023(void * p1);
void SwarmAi_Stub_0024(void);
s32 SwarmAi_Update_0025(void);
void SwarmAi_Update_0026(void * p1);
void SwarmAi_Update_0027(void * p1, void * p2);
void SwarmAi_Update_0028(void);
void SwarmAi_Get_0029(void * p1);
void SwarmAi_Update_0030(void * p1, void * p2);
void SwarmAi_Stub_0031(void);
void SwarmAi_Get_0032(void * p1);

/* ai/boss_floor_snap_render */
void SwarmAi_Update_0033(void * p1, void * p2);
void SwarmAi_Update_0034(s32 p1);
void SwarmAi_Update_0035(s32 p1);
void SwarmAi_Update_0036(s32 p1);
void SwarmAi_Update_0037(void * p1, s32 p2, void * p3);
s32 SwarmAi_Update_0038(void * p1);
void SwarmAi_Update_0039(void * p1, void * p2, void * p3);
void SwarmAi_Update_0040(void * p1, void * p2, void * p3);
void SwarmAi_Update_0041(s32 p1);

/* ai/volcano_queen_boss */
s32 SwarmAi_Dispatch_0042(s32 p1, s32 p2);
s32 SwarmAi_Update_0043(s32 p1, void * p2, void * p3);
void SwarmAi_Update_0044(void * p1, void * p2);
void SwarmAi_Update_0045(void * p1, s32 p2);
void SwarmAi_Stub_0046(void);
void SwarmAi_Update_0047(void * p1, void * p2);
void SwarmAi_Update_0048(void * p1, void * p2);
void SwarmAi_Update_0049(void * p1, void * p2);
void SwarmAi_Update_0050(s32 p1, void * p2);
void SwarmAi_Update_0051(s32 p1, void * p2);
void SwarmAi_Update_0052(s32 p1, void * p2);
void SwarmAi_Update_0053(s32 p1, void * p2);
void SwarmAi_Update_0054(s32 p1, void * p2);
void SwarmAi_Update_0055(void * p1, void * p2);
void SwarmAi_Update_0056(void * p1, void * p2);
s32 SwarmAi_Update_0057(s32 p1, s32 p2);

/* ai/cinema_cubic_spline_solver */
f32 SwarmAi_Calc_0058(void);
s32 SwarmAi_Dispatch_0059(s32 p1, s32 p2);
void SwarmAi_Update_0060(void * p1);
void SwarmAi_Update_0061(void * p1, void * p2);
s32 SwarmAi_Update_0062(void);
void SwarmAi_Update_0063(s32 p1, void * p2);
void SwarmAi_Update_0064(void * p1, void * p2, void * p3);
void SwarmAi_Update_0065(s32 p1, s32 p2, void * p3, void * p4);
void SwarmAi_Update_0066(s32 p1, void * p2, void * p3, void * p4);
void SwarmAi_Update_0067(void * p1);
s32 SwarmAi_Update_0068(s32 p1);

/* ai/cinema_shot_timeline */
s32 SwarmAi_Calc_0069(void * p1, s32 p2, s32 p3, s32 p4);
void *SwarmAi_Update_0070(void *out_pos, f32 sample_time);
void *SwarmAi_Update_0071(void *out_pos, f32 sample_time);
s32 SwarmAi_Update_0072(void * p1, s32 p2);
f32 SwarmAi_Update_0073(f32 p1);
f32 SwarmAi_Update_0074(f32 p1);
void SwarmAi_Update_0075(void * p1);

/* ai/cinema_letterbox_fade */
void SwarmAi_Update_0076(s32 p1);
s32 SwarmAi_Update_0077(void);
void SwarmAi_Update_0078(void * p1);
void SwarmAi_Update_0079(s32 p1, void * p2);
void * SwarmAi_Update_0080(s32 p1);

/* ai/cinema_directory_fx_events */
void SwarmAi_Update_0081(s32 p1);
s32 SwarmAi_Update_0082(void);
void SwarmAi_Update_0083(void);
s32 SwarmAi_Update_0084(s32 p1);
void SwarmAi_Get_0085(void);
void SwarmAi_Update_0086(s32 p1);
s32 SwarmAi_Update_0087(s32 p1);
s32 SwarmAi_Update_0088(s32 p1);
f32 SwarmAi_Update_0089(void);
void * SwarmAi_Update_0090(void);
void *SwarmAi_Update_0091(s32 p1);
s32 SwarmAi_Update_0092(void);
s32 SwarmAi_Stub_0093(s32 p1);
s32 SwarmAi_Get_0094(s32 p1, s32 p2);
void SwarmAi_Get_0095(s32 p1, s32 p2, s32 p3);
s32 SwarmAi_Update_0096(s32 p1);

/* ai/cinema_track_value_editor */
void SwarmAi_Update_0097(void * p1);
s32 SwarmAi_Update_0098(void *shot_table);
s32 SwarmAi_Get_0099(void);
s32 SwarmAi_Update_0100(void);
f32 SwarmAi_Calc_0101(f32 p1, f32 p2, f32 p3);
f32 SwarmAi_Calc_0102(f32 p1, f32 p2, f32 p3);
void *SwarmAi_Update_0103(s32 shot_index);
u32 SwarmAi_Update_0104(s32 shot_index);
s32 SwarmAi_Update_0105(s32 shot_index);
void *SwarmAi_Update_0106(s32 shot_index);
s32 SwarmAi_Update_0107(void);
s32 SwarmAi_Get_0108(void * p1);
char *SwarmAi_Step_0109(void *item);
s32 SwarmAi_Dispatch_0110(s32 p1);
s32 SwarmAi_Dispatch_0111(void *item, void *menu);
void SwarmAi_Dispatch_0112(void * p1, void * p2);

/* ai/runtime_menu_widgets */
void SwarmAi_Update_0113(void * p1, void * p2, void * p3, void * p4, s32 p5, s32 p6);
void SwarmAi_Update_0114(void * p1, void * p2, void * p3, void * p4);
void SwarmAi_Update_0115(void * p1, void * p2, void * p3, void * p4);
void SwarmAi_Update_0116(void * p1, void * p2, void * p3, void * p4);
void SwarmAi_Update_0117(void * p1, void * p2, void * p3, s32 p4, s32 p5, void * p6, s32 p7, s32 p8);

/* ai/runtime_menu_navigation */
void SwarmAi_Get_0118(void * p1, s32 p2);
s32 SwarmAi_Update_0119(void * p1, s32 p2);
void SwarmAi_Update_0120(void * p1, s32 p2);

/* anim/pose_state_tables */
void AnimPose_Update_0001(s32 p1, void * p2);
void AnimPose_Update_0002(s32 p1, s32 p2);
void AnimPose_Get_0003(void * p1, void * p2);
void AnimPose_Update_0004(void * p1, s32 p2);
void AnimPose_Get_0005(void * p1, void * p2);
s32 AnimPose_Get_0006(void * p1);
void * AnimPose_Get_0007(void * p1);
void AnimPose_Update_0008(void * p1, void * p2);
void AnimPose_Get_0009(void * p1, void * p2);
void * AnimPose_Get_0010(void * p1);
void AnimPose_Update_0011(void * p1, void * p2);
void AnimPose_Update_0012(void * p1, void * p2);
void AnimPose_Update_0013(void * p1, void * p2);
void AnimPose_Update_0014(void * p1, void * p2);
void AnimPose_Update_0015(void * p1, void * p2);
void AnimPose_Update_0016(void * p1, void * p2);

/* anim/pose_hit_fade_transitions */
s32 AnimPose_Get_0017(void *p1);
void AnimPose_Update_0018(void * p1, void * p2, void * p3);
void AnimPose_Update_0019(void * p1, void * p2, void * p3);
s32 AnimPose_Stub_0020(void);
void AnimPose_Get_0021(void * p1, void * p2);
void AnimPose_Get_0022(void * p1, void * p2);
void AnimPose_Update_0023(s32 p1, s32 p2);
s16 AnimPose_Get_0024(void * p1);
void AnimPose_Update_0025(void * p1, void * p2);
s16 AnimPose_Get_0026(void * p1);
void AnimPose_Update_0027(void * p1);
void AnimPose_Update_0028(void * p1, void * p2);
void AnimPose_Get_0029(void * p1, void * p2);
void AnimPose_Calc_0030(void * p1);
void AnimPose_Update_0031(void * p1, void * p2);
void AnimPose_Update_0032(void * p1);

/* anim/pose_mesh_visibility */
void AnimPose_Update_0033(void * p1, void * p2);
void AnimPose_Update_0034(void * p1);
void AnimPose_Update_0035(void * p1, void * p2, void * p3);
void AnimPose_Update_0036(void * p1, void * p2, void * p3);
void AnimPose_Update_0037(void * p1, void * p2, void * p3);
void AnimPose_Update_0038(void * p1, void * p2, s32 p3);
void AnimPose_Get_0039(void * p1, void * p2);
void AnimPose_Update_0040(void * p1, void * p2);
void AnimPose_Get_0041(void * p1, void * p2);
s32 AnimPose_Stub_0042(void * p1, void * p2);
void AnimPose_Update_0043(void * p1, void * p2);
void AnimPose_Update_0044(void * p1, void * p2, void * p3);
void AnimPose_Update_0045(void * p1);
void AnimPose_Update_0046(void * p1);
void AnimPose_Update_0047(void * p1, void * p2);
void AnimPose_Update_0048(void * p1);

/* anim/pose_path_audio_swaps */
void AnimPose_Update_0049(void * p1, void * p2, void * p3);
void AnimPose_Update_0050(void * p1);
void AnimPose_Get_0051(void * p1, void * p2, void * p3);
void AnimPose_Update_0052(void * p1, void * p2);
void AnimPose_Update_0053(void * p1, void * p2);
void AnimPose_Get_0054(void * p1);
void AnimPose_Get_0055(void * p1, void * p2);
void AnimPose_Update_0056(void * p1, void * p2);
void AnimPose_Get_0057(void * p1, void * p2);
void AnimPose_Update_0058(void * p1, void * p2, void * p3);
void AnimPose_Get_0059(void * p1);
s32 AnimPose_Stub_0060(void);
void AnimPose_Stub_0061(void);
void AnimPose_Update_0062(void * p1, void * p2);
void AnimPose_Stub_0063(void * p1, void * p2);
void AnimPose_Update_0064(void * p1, void * p2);

/* anim/pose_playback_tracking */
void AnimPose_Update_0065(s32 p1);
void AnimPose_Update_0066(void * p1, void * p2, void * p3);
void AnimPose_Calc_0067(void * p1);
void AnimPose_Get_0068(void * p1, void * p2);
void AnimPose_Get_0069(void * p1, void * p2);
void AnimPose_Stub_0070(void * p1, void * p2);
void AnimPose_Update_0071(void * p1);
void AnimPose_Calc_0072(s32 p1, void * p2);
void AnimPose_Stub_0073(void * p1, void * p2);
void AnimPose_Stub_0074(void * p1, void * p2);
void AnimPose_Update_0075(void * p1, void * p2);
void AnimPose_Update_0076(void * p1);
void AnimPose_Update_0077(void * p1, void * p2);
void AnimPose_Update_0078(void * p1, void * p2);
void AnimPose_Update_0079(void * p1, void * p2);
void AnimPose_Calc_0080(void * p1, void * p2);

/* anim/pose_flight_mesh_render */
void AnimPose_Update_0081(void * p1, void * p2);
void AnimPose_Update_0082(void * p1);
void AnimPose_Update_0083(void * p1, void * p2);
void AnimPose_Update_0084(void * p1, void * p2);
void AnimPose_Update_0085(void * p1, void * p2, void * p3, void * p4);
void AnimPose_Update_0086(void * p1, void * p2);
void AnimPose_Update_0087(void * p1, s32 p2, void * p3);
void AnimPose_Update_0088(void * p1, void * p2);
void AnimPose_Update_0089(void * p1, void * p2);
void AnimPose_Update_0090(s32 p1, void * p2);
void AnimPose_Stub_0091(void);
void AnimPose_Update_0092(void * p1, void * p2);
void AnimPose_Update_0093(void * p1, void * p2, void * p3);
s32 AnimPose_Get_0094(void);
void AnimPose_Get_0095(u32 p1, u32 p2, s32 p3);
void AnimPose_Get_0096(void * p1, s8 p2, s32 p3);

/* anim/pose_bsearch_easing_math */
s32 AnimPose_Get_0097(u32 p1, s32 p2, s32 p3);
u32 AnimPose_Get_0098(s32 p1, s32 p2, u32 p3);
s32 AnimPose_Get_0099(s32 p1, s32 p2, u32 p3, void * p4, void * p5);
f32 AnimPose_Update_0100(f32 p1);
s32 AnimPose_Get_0101(u32 p1);
s32 AnimPose_Get_0102(u32 p1);
void AnimPose_Update_0103(void);
void AnimPose_Update_0104(void);
void AnimPose_Update_0105(s32 p1);
void AnimPose_Update_0106(s32 p1, s32 p2);
s32 AnimPose_Calc_0107(f32 p1);
s32 AnimPose_Get_0108(s32 p1, s32 p2);
s32 AnimPose_Get_0109(s32 p1, s32 p2);
s32 AnimPose_Get_0110(s32 p1);
f32 AnimPose_Step_0111(f32 p1, f32 p2);
f32 AnimPose_Get_0112(f32 p1, f32 p2);

/* anim/pose_aim_quat_elevation */
s32 AnimPose_Get_0113(void * p1);
void * AnimPose_Get_0114(void * p1, void * p2);
s32 AnimPose_Get_0115(void * p1, void * p2);
s32 AnimPose_Get_0116(void * p1, void * p2);
s32 AnimPose_Calc_0117(s32 p1);
s32 AnimPose_Get_0118(void * p1);
f32 AnimPose_Dispatch_0119(void * p1);
f32 AnimPose_Dispatch_0120(void * p1);
void * AnimPose_Update_0121(void * p1, void * p2, f32 p3, f32 p4, f32 p5, s32 p6);
void * AnimPose_Update_0122(void * p1, void * p2, f32 p3, f32 p4, f32 p5);
f32 AnimPose_Update_0123(void * p1);
void * AnimPose_Update_0124(void * p1);
void * AnimPose_Update_0125(void * p1, void * p2);
s32 AnimPose_Get_0126(void * p1);
s32 AnimPose_Get_0127(void * p1);
s32 AnimPose_Get_0128(void * p1);

/* anim/pose_kind_tag_queries */
void * AnimPose_Get_0129(void * p1);
void * AnimPose_Get_0130(void * p1);
void * AnimPose_Get_0131(void * p1);
void * AnimPose_Get_0132(void * p1);
void * AnimPose_Get_0133(void * p1);
void * AnimPose_Get_0134(void * p1);
void * AnimPose_Get_0135(void * p1);
void * AnimPose_Get_0136(void * p1);
void * AnimPose_Get_0137(void * p1);
void * AnimPose_Get_0138(void * p1);
void * AnimPose_Get_0139(void * p1);
void * AnimPose_Get_0140(void * p1);
void * AnimPose_Get_0141(void * p1);
s32 AnimPose_Get_0142(void * p1);
s32 AnimPose_Get_0143(void * p1);
void * AnimPose_Get_0144(void * p1);

/* anim/pose_flag_gating */
s32 AnimPose_Get_0145(void * p1);
s32 AnimPose_Get_0146(void * p1);
s32 AnimPose_Get_0147(void * p1);
s32 AnimPose_Get_0148(void * p1);
s32 AnimPose_Get_0149(void * p1);
s32 AnimPose_Get_0150(void * p1);
s32 AnimPose_Get_0151(void * p1);
s32 AnimPose_Get_0152(void * p1);
s32 AnimPose_Get_0153(void);
s32 AnimPose_Get_0154(void * p1);
s32 AnimPose_Get_0155(void * p1);
s32 AnimPose_Update_0156(void * p1);
s32 AnimPose_Get_0157(void * p1);
s32 AnimPose_Get_0158(void * p1);
f32 AnimPose_Calc_0159(void * p1);
f32 AnimPose_Calc_0160(void * p1);

/* anim/pose_ground_sector_bounds */
f32 AnimPose_Calc_0161(void * p1);
f32 AnimPose_Update_0162(void * p1);
f32 AnimPose_Calc_0163(void * p1);
void AnimPose_Update_0164(void * p1, void * p2, void * p3);
s32 AnimPose_Update_0165(void * p1);
f32 AnimPose_Update_0166(void * p1, f32 p2, f32 p3);
f32 AnimPose_Update_0167(void * p1, void * p2);
void AnimPose_Update_0168(void * p1, void * p2);
f32 AnimPose_Update_0169(void * p1);
s32 AnimPose_Update_0170(void * p1);
void AnimPose_Update_0171(void * p1, f32 p2, f32 p3, f32 p4, void * p5, void * p6, s32 p7, s32 p8);
void *SwarmAnimHandle_QueryResource(const SwarmAnimHandle *handle);
f32 AnimPose_Update_0172(void * p1);
f32 AnimPose_Update_0173(void * p1);
f32 AnimPose_Calc_0174(void * p1);
f32 AnimPose_Calc_0175(void * p1);

/* anim/pose_decal_surface_flow */
u16 AnimPose_Update_0176(void * p1);
void AnimPose_Update_0177(void * p1, s32 p2, s32 p3, s32 p4, s32 p5, f32 p6);
u8 AnimPose_Update_0178(void * p1);
void * AnimPose_Update_0179(void * p1, void * p2);
void AnimPose_Update_0180(void * p1, void * p2, void * p3, s32 p4);

/* anim/scene_actor_track_bitset */
s32 Anim_Get_0001(void * p1, s32 p2, s32 p3, s32 p4, void * p5, s32 p6);
void Anim_Update_0002(void * p1);
void * Anim_Update_0003(void * p1, u8 p2);
void *Anim_Update_0004(void * p1, u8 p2, s16 p3);
s32 Anim_Update_0005(void * p1, s32 p2, void * p3);
void Anim_Update_0006(void * p1, s32 p2, s32 p3, s32 p4);
void Anim_Step_0007(void * p1);
void Anim_Update_0008(void * p1);
s32 Anim_Get_0009(void * p1, void * p2);
void Anim_Update_0010(void * p1, s32 p2, u32 p3, void * p4, void * p5);
void Anim_Update_0011(void * p1);
void Anim_Update_0012(void * p1);
void Anim_Update_0013(void * p1, s32 p2, s32 p3, s32 p4);
void Anim_Update_0014(void * p1, s32 p2, s32 p3, s32 p4, s32 p5, s32 p6);
s32 Anim_Update_0015(void * p1, s32 p2, s32 p3, s32 p4, s32 p5);
s32 Anim_Update_0016(void * p1, s32 p2, s32 p3);

/* anim/scene_bitset_quicksort */
s32 Anim_Update_0017(void * p1, s32 p2, s32 p3);
s32 Anim_Update_0018(void * p1, s32 p2, s32 p3);
s32 Anim_Update_0019(void * p1, s32 p2, s32 p3);
s32 Anim_Update_0020(void * p1, s32 p2);
void Anim_Get_0021(void * p1, void * p2);
s32 Anim_Calc_0022(void * p1, void * p2);
s32 Anim_Calc_0023(void * p1, void * p2);
void Anim_Update_0024(void * p1, void * p2, f32 p3);
s32 Anim_Get_0025(void);
s32 Anim_Update_0026(void * p1);
void * Anim_Get_0027(void * p1, s32 p2);
void Anim_Update_0028(void * p1);
s32 Anim_Update_0029(void * p1, s32 p2);
s32 Anim_Update_0030(void * p1, s32 p2);
s32 Anim_Update_0031(void * p1, s32 p2, s32 p3, void * p4, void * p5);
void Anim_Get_0032(void * p1, void * p2, s32 p3, void * p4, void * p5);

/* anim/dynamic_decal_mesh_pool */
s32 Anim_Update_0033(void * p1, s32 p2, s32 p3, f32 p4, s32 p5, s32 p6, s32 p7, s32 p8, s32 p9, s32 p10, f32 p11);
void Anim_Update_0034(void * p1);
void Anim_Get_0035(void * p1);
void Anim_Update_0036(void * p1);
void Anim_Get_0037(void * p1);
void Anim_Update_0038(void * p1, void * p2);
void Anim_Update_0039(void * p1, void * p2);
s32 Anim_Update_0040(s32 p1);
s32 Anim_Get_0041(void * p1, void * p2);
s32 Anim_Update_0042(void * p1, s32 p2, s32 p3, s32 p4, s32 p5, s32 p6, s32 p7, s32 p8, s32 p9, s32 p10, f32 p11, f32 p12, f32 p13, void * p14);
s32 Anim_Update_0043(s32 p1, s32 p2);
void Anim_Update_0044(void * p1);
s32 Anim_Update_0045(void * p1, s32 p2, s32 p3, s32 p4, s32 p5, s32 p6, s32 p7, s32 p8, s32 p9, f32 p10, s32 p11, s32 p12, s32 p13, s32 p14, s32 p15, s32 p16, void * p17);
void Anim_Update_0046(void * p1, s32 p2);
s32 Anim_Update_0047(s32 p1, s32 p2);
void Anim_Update_0048(s32 p1, void * p2);

/* anim/scene_light_pool_color */
void Anim_Update_0049(s32 p1);
s32 Anim_Get_0050(void);
void Anim_Update_0051(void * p1, f32 p2, f32 p3, f32 p4, s32 p5, void * p6);
void * Anim_Update_0052(void * p1);
s32 Anim_Update_0053(s32 p1, s32 p2);
void Anim_Update_0054(s32 p1, void * p2);
s32 Anim_Stub_0055(void * p1);
void * Anim_Get_0056(void * p1, void * p2);
void Anim_Stub_0057(void * p1);
void Anim_Stub_0058(void);
void Anim_Update_0059(void * p1, void * p2);
void Anim_Get_0060(s8 p1, s8 p2, s8 p3, s8 p4, void * p5, void * p6, void * p7);
void Anim_Get_0061(s32 p1, s8 p2, s8 p3, s8 p4, void * p5, void * p6, void * p7);
void Anim_Get_0062(s32 p1, s32 p2, s32 p3, s32 p4, void * p5, void * p6, void * p7);
void Anim_Update_0063(void * p1, s32 p2, s32 p3, s32 p4);
void Anim_Update_0064(void * p1, f32 p2);

/* anim/projectile_effect_steering */
void Anim_Update_0065(void * p1);
void Anim_Update_0066(void * p1);
void Anim_Update_0067(void * p1);

/* audio/mixer_request_queue */
void AudioMix_Update_0001(void * p1);
void *SwarmAudio_GetStateBuffer(void);
void AudioMix_Stub_0002(void);
s32 AudioMix_Update_0003(void * p1, void * p2, void * p3, s32 p4, s32 p5);
void AudioMix_Update_0004(void * p1);
void AudioMix_Update_0005(void * p1, s32 p2);
void AudioMix_Get_0006(void * p1);
void AudioMix_Update_0007(void * p1, s32 p2);
void AudioMix_Update_0008(void * p1, s32 p2, s32 p3, void * p4);
void AudioMix_Get_0009(void * p1, s32 p2);
void AudioMix_Get_0010(void * p1, s32 p2);
void AudioMix_Get_0011(void * p1, s32 p2);
void AudioMix_Get_0012(void * p1, s32 p2);
void AudioMix_Get_0013(void * p1, s32 p2);
void AudioMix_Get_0014(void * p1, void * p2);
s16 AudioMix_Stub_0015(void * p1);

/* audio/mixer_status_debug_overlay */
s16 AudioMix_Stub_0016(void * p1);
s8 AudioMix_Stub_0017(void * p1);
s8 AudioMix_Stub_0018(void * p1);
s16 AudioMix_Stub_0019(void * p1);
s16 AudioMix_Stub_0020(void * p1);
u32 AudioMix_Stub_0021(void * p1);
s8 AudioMix_Stub_0022(void * p1);
s8 AudioMix_Stub_0023(void * p1);
s16 AudioMix_Stub_0024(void * p1);
s32 AudioMix_Stub_0025(void * p1);
s16 AudioMix_Stub_0026(void * p1);
s16 AudioMix_Stub_0027(void * p1);
s16 AudioMix_Get_0028(void * p1);
void AudioMix_Update_0029(void * p1, s32 p2);
s32 AudioMix_Update_0030(void * p1);
s32 AudioMix_Update_0031(s32 p1, s32 p2, f32 p3);

/* audio/perf_memory_telemetry */
s32 AudioMix_Update_0032(s32 p1, s32 p2, f32 p3);

/* audio/debug_label_bevel_ui */
s32 AudioMix_Get_0033(s32 p1);
s32 AudioMix_Get_0034(s32 p1);
s32 AudioMix_Calc_0035(s32 p1);
void AudioMix_Get_0036(s32 p1, s32 p2, s32 p3, s32 p4, s32 p5, u8 p6, u8 p7, u8 p8, u8 p9);
void AudioMix_Get_0037(s32 p1, s32 p2, s32 p3, s32 p4, s32 p5, s32 p6, u8 p7, u8 p8, u8 p9, u8 p10);
void AudioMix_Update_0038(s32 p1, f32 p2, f32 p3, f32 p4, f32 p5, s32 p6, s32 p7, s32 p8);
void AudioMix_Update_0039(void);

/* audio/rdp_intensity_tile_load */
void AudioMix_Update_0040(void);
void AudioMix_Update_0041(void);

/* audio/seq_event_tempo_queue */
void AudioSynth_Update_0001(void * p1, void * p2);
void AudioSynth_Update_0002(void * p1);
void AudioSynth_Update_0003(s32 p1, void * p2);
void AudioSynth_Calc_0004(void * p1, f32 p2);
f32 AudioSynth_Calc_0005(s32 p1);
void AudioSynth_Update_0006(s32 p1);
void AudioSynth_Update_0007(s32 p1, s32 p2);
void AudioSynth_Update_0008(s32 p1, s32 p2, s8 p3);
void AudioSynth_Step_0009(s32 p1);
void AudioSynth_Update_0010(s32 p1, s32 p2);
void AudioSynth_Update_0011(s32 p1, s16 p2);
void AudioSynth_Update_0012(s32 p1);
void AudioSynth_Update_0013(void * p1, s32 p2, s32 p3);
s32 AudioSynth_Update_0014(void * p1, void * p2);
s32 AudioSynth_Update_0015(void * p1, void * p2, s32 p3);
void AudioSynth_Update_0016(void * p1);

/* audio/audio_heap_midi_setup */
void AudioSynth_Update_0017(void * p1, s16 p2);
void AudioSynth_Get_0018(void * p1, void * p2, s32 p3);
void * AudioSynth_Get_0019(s32 p1, s32 p2, s32 p3, s32 p4, s32 p5);
s32 AudioSynth_Update_0020(s32 p1, s32 p2, s32 p3);
void AudioSynth_Update_0021(void * p1, void * p2);
s32 AudioSynth_Dispatch_0022(s32 p1);
void AudioSynth_Update_0023(void * p1);
void AudioSynth_Update_0024(void * p1, void * p2);
void * AudioSynth_Get_0025(void * p1, s32 p2, s32 p3, s32 p4);
void AudioSynth_Get_0026(void * p1, s32 p2);
s32 AudioSynth_Update_0027(void * p1, s32 p2, s32 p3);
void * AudioSynth_Get_0028(void * p1, s32 p2, s32 p3);

/* audio/seq_channel_midi_parser */
void * AudioSynth_Update_0029(void * p1, s32 p2, s32 p3, s32 p4);
s16 AudioSynth_Get_0030(void * p1, void * p2);
s32 AudioSynth_Get_0031(void * p1, s32 p2);
s32 AudioSynth_Get_0032(void * p1, void * p2);
void AudioSynth_Update_0033(void * p1, void * p2);
void AudioSynth_Calc_0034(void * p1);
void AudioSynth_Calc_0035(void * p1, s32 p2);
void AudioSynth_Get_0036(void * p1, void * p2, s32 p3);
void AudioSynth_Update_0037(void * p1, void * p2, s32 p3);
void AudioSynth_Update_0038(void * p1, void * p2);
void AudioSynth_Update_0039(void * p1);
void AudioSynth_Update_0040(void * p1, void * p2);
void AudioSynth_Calc_0041(void * p1, f32 p2);
void AudioSynth_Update_0042(void * p1, void * p2);
void AudioSynth_Update_0043(void * p1, void * p2, s32 p3);
s32 AudioSynth_Stub_0044(void * p1);

/* audio/midi_marker_voice_alloc */
f32 AudioSynth_Calc_0045(void * p1, s32 p2, s32 p3);
s32 AudioSynth_Calc_0046(void * p1, f32 p2, s32 p3);
void AudioSynth_Update_0047(void * p1, void * p2, u32 p3);
void AudioSynth_Get_0048(void * p1, void * p2);
void AudioSynth_Get_0049(void * p1, void * p2);
s32 AudioSynth_Update_0050(void * p1, void * p2);
u32 AudioSynth_Get_0051(void * p1);
u8 AudioSynth_Get_0052(void * p1);
s16 AudioSynth_Get_0053(void * p1);
s32 AudioSynth_Get_0054(void * p1);
void SwarmListNode_Unlink(SwarmListNode *node);
void SwarmListNode_InsertAfter(SwarmListNode *node, SwarmListNode *prev_node);
void AudioSynth_Update_0055(void * p1, void * p2);
void AudioSynth_Update_0056(void * p1);
s32 AudioSynth_Calc_0057(void * p1, void * p2);
void AudioSynth_Get_0058(void * p1, s16 p2);

/* audio/sound_player_lifecycle */
s32 AudioSynth_Get_0059(void * p1);
void AudioSynth_Step_0060(void);
void AudioSynth_Update_0061(void * p1, void * p2, s16 p3);
s32 AudioSynth_Dispatch_0062(void * p1, s32 p2);
void AudioSynth_Update_0063(void * p1);
void AudioSynth_Update_0064(void * p1, s32 p2);
s32 AudioSynth_Update_0065(s32 p1, f32 p2);
void AudioSynth_Update_0066(void * p1);
void AudioSynth_Update_0067(void * p1, s8 p2);
void AudioSynth_Update_0068(void * p1, s8 p2);
void AudioSynth_Update_0069(void * p1, s32 p2);
void AudioSynth_Get_0070(void * p1, s16 p2, s32 p3);
void SwarmTaskControl_SetStateCode(SwarmTaskControl *task, s16 state_code);
void AudioSynth_Update_0071(void * p1, s16 p2);
s32 SwarmTaskRunner_DispatchStateEvent(SwarmTaskRunner *runner);
void AudioSynth_Update_0072(void * p1, void * p2);

/* audio/synth_voice_frame_driver */
s32 AudioSynth_Update_0073(void * p1, void * p2, void * p3);
s32 AudioSynth_Update_0074(void * p1, void * p2, s16 p3);
void AudioSynth_Step_0075(void * p1);
void AudioSynth_Update_0076(void * p1, void * p2);
void AudioSynth_Update_0077(void * p1, void * p2, s8 p3);
void AudioSynth_Update_0078(void * p1, void * p2, s32 p3);
void AudioSynth_Update_0079(void * p1, void * p2, f32 p3);
void AudioSynth_Step_0080(void * p1, void * p2, s16 p3);
void AudioSynth_Update_0081(void * p1, void * p2, s16 p3, s32 p4);
void AudioSynth_Update_0082(void * p1, void * p2, s32 p3);
void AudioSynth_Update_0083(void * p1, void * p2, s32 p3, f32 p4, s32 p5, s32 p6, s32 p7, s32 p8);
void AudioSynth_Update_0084(void * p1, void * p2);
void AudioSynth_Update_0085(void * p1, void * p2);
void * AudioSynth_Update_0086(void * p1, void * p2, s32 p3, s32 p4);
SwarmFreeNode *SwarmAllocator_PopFreeNode(void);
void AudioSynth_Get_0087(void * p1);

/* audio/synth_voice_sample_utils */
void AudioSynth_Update_0088(void * p1, void * p2);
void AudioSynth_Update_0089(void * p1);
s32 AudioSynth_Calc_0090(void * p1, s32 p2);

/* boot/rom_cache_async_loader */
void * Boot_Update_0001(s32 p1);
s32 Boot_Update_0002(void);
s32 Boot_Update_0003(s32 p1, s32 p2, s32 p3, s32 p4, s32 p5, s32 p6, void * p7, s32 p8);
s32 Boot_Update_0004(s32 p1, s32 p2, s32 p3, s32 p4, s32 p5, void * p6, void * p7, void * p8, s32 p9);
void Boot_Update_0005(void);
s32 Boot_Update_0006(s32 p1, s32 p2);

/* boot/rom_cache_pin_memmap */
void Boot_Update_0007(s32 p1, s32 p2, s32 p3, s32 p4);
s32 Boot_Stub_0008(void * p1);
void Boot_Get_0009(void * p1);
void Boot_Get_0010(void * p1);
void Boot_Update_0011(void);
s32 Boot_Update_0012(s32 p1, s32 p2, s32 p3);
s32 Boot_Update_0013(s32 p1, s32 p2);
void Boot_Update_0014(void * p1);
void Boot_Update_0015(s32 p1, void * p2);
void Boot_Update_0016(s32 p1, void * p2);
void Boot_Update_0017(void);
void Boot_Update_0018(s32 p1, s32 p2);
s32 Boot_Update_0019(void);
void Boot_Update_0020(void * p1, void * p2);
void Boot_Update_0021(void * p1);
void Boot_Update_0022(void * p1, void * p2, void * p3);

/* boot/rom_cache_offset_alloc */
void Boot_Update_0023(void * p1, void * p2);
void Boot_Update_0024(u32 p1);
void *Boot_Update_0025(s32 p1, void * p2, s32 p3, void * p4);
s32 Boot_Update_0026(s32 p1, void * p2, s32 p3, s32 p4, s32 p5, s32 p6, void * p7);
void * Boot_Update_0027(void * p1, void * p2, s32 p3);
void *Boot_Update_0028(void * p1, void * p2, u32 p3);
void Boot_Step_0029(s32 p1);
s32 Boot_Get_0030(void);
s32 Boot_Get_0031(void);
s32 Boot_Get_0032(void);
s32 Boot_Get_0033(void);
s32 Boot_Get_0034(void);
s32 Boot_Get_0035(void);
s32 Boot_Stub_0036(void);
s32 Boot_Update_0037(s32 p1, s32 p2, s32 p3, s32 p4);
void Boot_Update_0038(void * p1);

/* boot/rom_cache_eviction_ring */
s32 Boot_Update_0039(s32 p1);
void Boot_Update_0040(void * p1);
s32 Boot_Update_0041(s32 p1, s32 p2);
s32 Boot_Update_0042(u32 p1, s32 p2, s32 p3);
void Boot_Update_0043(void * p1);
void Boot_Update_0044(void);
void Boot_Get_0045(s32 p1);
void Boot_Update_0046(void * p1);
void Boot_Update_0047(void * p1);
s32 Boot_Update_0048(void);
void Boot_Update_0049(void * p1);
s32 Boot_Update_0050(s32 p1);
void Boot_Update_0051(s32 p1);
s32 Boot_Get_0052(s32 p1, s32 p2);
void Boot_Get_0053(void * p1);
s32 Boot_Get_0054(void * p1, s32 p2);

/* boot/texture_swizzle_tlut_setup */
void Boot_Update_0055(void * p1, void * p2);
s32 Boot_Dispatch_0056(s32 p1, s32 p2, s32 p3, s32 p4, s32 p5, s32 p6, s32 p7, s32 p8, s32 p9);
void Boot_Update_0057(void * p1, s32 p2);
void * Boot_Update_0058(void * p1);
void * Boot_Update_0059(void * p1);
void Boot_Update_0060(void * p1, void * p2);
void Boot_Step_0061(void);

/* boot/rdp_state_cache_helpers */
void Boot_Get_0062(s32 p1);
s32 Boot_Get_0063(s32 p1);
void Boot_Update_0064(s32 p1, s32 p2, s32 p3);

/* boot/material_rdp_combiner */
s32 Boot_Dispatch_0065(void * p1, s8 p2, u16 p3);

/* boot/debug_text_fb_fill */
void SysInit_Update_0001(u32 p1);
void SysInit_Update_0002(s32 p1);
void SysInit_Update_0003(s32 p1);
void SysInit_Update_0004(s32 p1);
void SysInit_Get_0005(s32 p1, s32 p2, s32 p3);
void SysInit_Get_0006(s32 p1, s32 p2, s32 p3);
void SysInit_Get_0007(void);
void SysInit_Get_0008(void);
void SysInit_Update_0009(void * p1);
void SysInit_Update_0010(void);
void SysInit_Get_0011(void);
s32 SysInit_Get_0012(void);
s32 SysInit_Get_0013(void);
void SysInit_Step_0014(void);
void SysInit_Update_0015(void);
void SysInit_Get_0016(void);

/* boot/cold_boot_tlb_paging */
void SysInit_Update_0017(void);
s32 SysInit_Update_0018(void);
void SysInit_Stub_0019(void);
s32 SysInit_Get_0020(s32 p1);
void SysInit_Stub_0021(void);
void SysInit_Update_0022(void);
void SysInit_Update_0023(void);
s32 SysInit_Get_0024(void);
void SysInit_Update_0025(s16 p1, void * p2, void * p3);
void SysInit_Update_0026(void * p1, s32 p2);
void SysInit_Update_0027(void);
void SysInit_Get_0028(void);
void SysInit_Update_0029(void);
s32 SysInit_Update_0030(s32 p1, s32 p2);
void SysInit_Update_0031(s32 p1);
void SysInit_Get_0032(void * p1);

/* boot/tlb_threads_midi_stream */
void SysInit_Update_0033(void);
void SysInit_Update_0034(void);
void SysInit_Get_0035(void * p1, void * p2);
void SysInit_Get_0036(void * p1, void * p2);
void SysInit_Get_0037(void * p1, void * p2);
s32 SysInit_Get_0038(s32 p1);
s32 SysInit_Update_0039(void);
void SysInit_Update_0040(void * p1);
void SysInit_Update_0041(void * p1);
void SysInit_Update_0042(void * p1);
s32 SysInit_Step_0043(s32 p1, s32 p2, s32 p3, s32 p4, s32 p5, s32 p6);
void SysInit_Step_0044(void);
void SysInit_Get_0045(void);
s32 SysInit_Update_0046(void * p1, s32 p2, void * p3);
void SysInit_Update_0047(void * p1, void * p2, u32 p3);
u8 SysInit_Get_0048(s32 p1, s32 p2);

/* boot/compressed_midi_reader */
void SysInit_Update_0049(void * p1, void * p2);
void SysInit_Update_0050(void * p1, void * p2);
void * SysInit_Stub_0051(void * p1);
f32 SysInit_Calc_0052(void * p1, s32 p2, s32 p3);
s32 SysInit_Calc_0053(void * p1, s32 p2, s32 p3);
void SysInit_Get_0054(void * p1, void * p2);
void SysInit_Get_0055(void * p1, void * p2);
s32 SysInit_Get_0056(void * p1, void * p2);
s32 SysInit_Update_0057(s32 p1, s32 p2);
void * SysInit_Stub_0058(void * p1);
void SysInit_Update_0059(void * p1, void * p2);
s32 SysInit_Dispatch_0060(s32 p1);
s32 SysInit_Dispatch_0061(s32 p1);

/* boot/compressed_midi_events */
void SysInit_Update_0062(void * p1, void * p2);

/* camera/shake_render_scissor */
void Camera_Update_0001(void * p1, void * p2);
void Camera_Update_0002(void * p1, s32 p2);
void Camera_Update_0003(void * p1, f32 p2, f32 p3, f32 p4, f32 p5);

/* camera/splitscreen_viewport_cull */
void Camera_Update_0004(void * p1);
void Camera_Update_0005(void * p1, s32 p2);

/* camera/viewport_border_lens_flare */
void Camera_Update_0006(void * p1);
s32 Camera_Update_0007(s32 p1, s32 p2, s32 p3);
void Camera_Update_0008(s32 p1, void * p2);
void Camera_Update_0009(s32 p1, void * p2);
void Camera_Update_0010(void * p1, f32 p2, f32 p3, f32 p4, s32 p5, s32 p6);

/* camera/camera_projection_frustum */
void Camera_Update_0011(void * p1);
void Camera_Calc_0012(void * p1);
void Camera_Update_0013(void * p1, s32 p2, s32 p3, s32 p4, f32 p5, f32 p6, f32 p7, f32 p8, f32 p9, f32 p10, s32 p11, s32 p12, s32 p13, s32 p14, void * p15, f32 p16, f32 p17);
void Camera_Get_0014(void * p1, void * p2);
void Camera_Get_0015(void * p1, s16 p2);
void Camera_Calc_0016(void * p1);
void Camera_Update_0017(void * p1);
void Camera_Stub_0018(void * p1, s8 p2, s8 p3);
void Camera_Get_0019(void * p1, s8 p2, s8 p3, s8 p4, s32 p5, s32 p6, s32 p7, s32 p8);
void Camera_Get_0020(void * p1, void * p2, void * p3, void * p4);
void Camera_Update_0021(void * p1, void * p2, void * p3, void * p4);
s32 Camera_Get_0022(s32 p1);
void Camera_Calc_0023(void * p1, f32 p2, f32 p3, f32 p4, f32 p5, s32 p6, s32 p7, s32 p8, s32 p9);
s32 Camera_Update_0024(void * p1, f32 p2, f32 p3, f32 p4);
void Camera_Calc_0025(void * p1);
void Camera_Stub_0026(void);

/* camera/viewport_overlay_shake_alloc */
void Camera_Get_0027(void * p1);
void Camera_Get_0028(void * p1);
void Camera_Update_0029(void * p1, s32 p2);
void Camera_Get_0030(s32 p1);
void Camera_Update_0031(s32 p1, s32 p2);
void Camera_Stub_0032(void);
void Camera_Update_0033(void * p1, f32 p2, f32 p3, f32 p4, f32 p5, s32 p6, s32 p7, s32 p8, s32 p9);
s32 Camera_Update_0034(void * p1, s32 p2);
f32 Camera_Update_0035(void * p1, void * p2);
s32 Camera_Update_0036(void * p1, s32 p2, s32 p3);
s32 Camera_Update_0037(void * p1, s32 p2, void * p3, f32 p4);
s32 Camera_Update_0038(void * p1, void * p2, s32 p3, s32 p4, f32 p5);
void Camera_Update_0039(s32 p1, void * p2);
void Camera_Update_0040(s32 p1);
void Camera_Update_0041(void * p1);
s32 Camera_Update_0042(s32 p1, s32 p2);

/* camera/camera_oscillator_floor */
void Camera_Update_0043(s32 p1, s32 p2, s32 p3);
void Camera_Stub_0044(void * p1);
void Camera_Step_0045(void * p1);
void Camera_Step_0046(void * p1, f32 p2, s32 p3);
f32 Camera_Update_0047(void * p1);
void Camera_Calc_0048(void * p1);
void Camera_Calc_0049(void * p1, f32 p2, f32 p3, f32 p4, f32 p5, s32 p6, s32 p7, s32 p8, s32 p9);
s32 Camera_Update_0050(s32 p1);
void Camera_Stub_0051(void);
void Camera_Update_0052(void * p1);
void Camera_Update_0053(void * p1, s32 p2);
void Camera_Update_0054(void * p1, s32 p2);
void Camera_Update_0055(void * p1);
void Camera_Update_0056(void * p1);
f32 Camera_Update_0057(f32 p1, f32 p2, f32 p3);
s32 Camera_Update_0058(s32 p1, s32 p2, s32 p3, s32 p4, f32 p5, s32 p6);

/* camera/atmosphere_fade_uv_scroll */
s32 Camera_Calc_0059(void * p1, s32 p2, f32 p3, s32 p4, f32 p5, void * p6);
void Camera_Update_0060(void * p1, void * p2);

/* camera/demo_bitstream_playback */
void CameraScript_Get_0001(void * p1);
void CameraScript_Update_0002(void * p1);
void CameraScript_Update_0003(void * p1);
s32 CameraScript_Update_0004(void);
void CameraScript_Update_0005(void);
void CameraScript_Get_0006(void);
s32 CameraScript_Get_0007(void);
s32 CameraScript_Get_0008(void);
s32 CameraScript_Update_0009(void);
void CameraScript_Get_0010(void * p1, s32 p2, s32 p3, s32 p4, s32 p5, s32 p6, s32 p7);
void CameraScript_Get_0011(void * p1);
void CameraScript_Get_0012(void * p1);
void CameraScript_Get_0013(void * p1);
s32 CameraScript_Get_0014(s32 p1, u32 p2);
s32 CameraScript_Get_0015(void * p1);
s32 CameraScript_Get_0016(void * p1, s32 p2);

/* camera/script_bitstream_manager */
void CameraScript_Update_0017(void * p1);
void CameraScript_Update_0018(void * p1);
void CameraScript_Get_0019(void * p1);
s32 CameraScript_Get_0020(void);
s32 CameraScript_Get_0021(void);
void CameraScript_Update_0022(void * p1);
void CameraScript_Update_0023(void * p1, s32 p2);
void CameraScript_Update_0024(void * p1);
void CameraScript_Update_0025(void * p1);
s32 CameraScript_Update_0026(void * p1);
void CameraScript_Update_0027(s32 p1, s32 p2);
void CameraScript_Update_0028(void * p1);
s16 CameraScript_Update_0029(void);
void * CameraScript_Update_0030(void * p1, s8 p2);
void CameraScript_Get_0031(void);
void CameraScript_Update_0032(void * p1);

/* camera/script_scene_transitions */
void CameraScript_Update_0033(void * p1);
void CameraScript_Update_0034(void * p1, s32 p2);

/* core/surface_effect_warp_cmd */
void CoreCmd_Update_0001(void * p1, void * p2);
void CoreCmd_Update_0002(void * p1, void * p2);
void CoreCmd_Update_0003(void * p1, void * p2, s16 p3, f32 p4, f32 p5, f32 p6, f32 p7);
s32 CoreCmd_Update_0004(void * p1);
void CoreCmd_Update_0005(s32 p1, s32 p2);
void CoreCmd_Get_0006(void * p1, void * p2);
s32 CoreCmd_Calc_0007(void * p1, void * p2);
s32 CoreCmd_Calc_0008(void * p1, void * p2);
void CoreCmd_Get_0009(void);
s32 CoreCmd_Dispatch_0010(void);
void CoreCmd_Update_0011(void);
s32 CoreCmd_Update_0012(void);
void CoreCmd_Update_0013(void);
s32 CoreCmd_Update_0014(s32 p1, s32 p2, void * p3);
void CoreCmd_Update_0015(void);
void CoreCmd_Update_0016(void);

/* core/engine_mode_ai_guards */
s32 CoreCmd_Stub_0017(void);
s32 CoreCmd_Get_0018(void);
u32 SwarmContext_GetActiveMode(void);
s32 CoreCmd_Calc_0019(void);
s32 CoreCmd_Calc_0020(void);
s32 CoreCmd_Update_0021(void);
s32 CoreCmd_Get_0022(void);
void CoreCmd_Update_0023(void * p1);
void CoreCmd_Update_0024(void * p1);
void CoreCmd_Get_0025(void);
void CoreCmd_Step_0026(void);
s32 CoreCmd_Get_0027(void);
void CoreCmd_Get_0028(void);
s32 CoreCmd_Update_0029(void);
void * CoreCmd_Get_0030(void);
void * CoreCmd_Get_0031(void);

/* core/engine_timing_controller_poll */
void CoreCmd_Step_0032(s32 p1);
f32 CoreCmd_Update_0033(void);
f32 CoreCmd_Calc_0034(void);
s32 CoreCmd_Get_0035(void);
s32 CoreCmd_Get_0036(void);
void CoreCmd_Update_0037(void);
void CoreCmd_Update_0038(s32 p1);
void CoreCmd_Update_0039(void);
void CoreCmd_Update_0040(void);
u32 CoreCmd_Get_0041(void);
void CoreCmd_Update_0042(void * p1);
void CoreCmd_Update_0043(void * p1, s8 p2, void * p3);
void *SwarmCommand_Dispatch(const SwarmCommandPacket *packet);
void *CoreCmd_Update_0044(void * p1);
void CoreCmd_Update_0045(void);
void CoreCmd_Update_0046(void);

/* core/controller_pak_input_edges */
void CoreCmd_Update_0047(void);
void CoreCmd_Update_0048(void * p1);
void CoreCmd_Calc_0049(void * p1, s8 p2, s32 p3, s32 p4);
void CoreCmd_Update_0050(void * p1);
void CoreCmd_Update_0051(void * p1, s32 p2);
void CoreCmd_Update_0052(void);
s32 CoreCmd_Update_0053(void * p1);
s32 CoreCmd_Update_0054(void * p1);
s32 CoreCmd_Update_0055(void * p1);
s32 CoreCmd_Update_0056(void * p1);
s32 CoreCmd_Update_0057(void * p1);
s32 CoreCmd_Update_0058(void * p1);
s32 CoreCmd_Update_0059(void * p1);
s32 CoreCmd_Update_0060(void * p1);
s32 CoreCmd_Update_0061(void * p1);
void CoreCmd_Update_0062(void);

/* core/controller_input_latch */
void CoreCmd_Get_0063(void * p1);
s32 CoreCmd_Update_0064(s32 p1);
void CoreCmd_Update_0065(void);
s32 CoreCmd_Update_0066(s32 p1);
s32 CoreCmd_Update_0067(s32 p1);
s32 CoreCmd_Get_0068(s32 p1);
s32 CoreCmd_Get_0069(s32 p1);
s32 CoreCmd_Get_0070(void);
s32 CoreCmd_Get_0071(void);
s32 CoreCmd_Get_0072(void);
u8 CoreCmd_Get_0073(s32 p1);
void CoreCmd_Get_0074(s32 p1);
void CoreCmd_Step_0075(s32 p1);
void CoreCmd_Get_0076(void);
void CoreCmd_Get_0077(void);
void CoreCmd_Update_0078(void * p1);

/* core/rumble_latch_scheduler_loop */
void CoreCmd_Update_0079(s32 p1);
void CoreCmd_Update_0080(void);
void CoreCmd_Update_0081(void);
void CoreCmd_Step_0082(void);
void CoreCmd_Get_0083(void);
void CoreCmd_Update_0084(s32 p1);
void CoreCmd_Update_0085(void * p1);
void CoreCmd_Update_0086(void * p1, s32 p2);
void CoreCmd_Update_0087(void);
void CoreCmd_Update_0088(void * p1);
void CoreCmd_Update_0089(void * p1);
void CoreCmd_Calc_0090(void);
void CoreCmd_Update_0091(void * p1, void * p2);
void CoreCmd_Calc_0092(void * p1);

/* core/frame_loop_zclear_threads */
void CoreCmd_Update_0093(void * p1, s32 p2, void * p3, s32 p4, s32 p5, s32 p6, f32 p7, f32 p8);
void CoreCmd_Update_0094(void * p1);
s32 CoreCmd_Dispatch_0095(void * p1);
void CoreCmd_Update_0096(void);
void CoreCmd_Get_0097(void * p1, s32 p2);
void * CoreCmd_Stub_0098(void * p1);
void * CoreCmd_Calc_0099(void * p1);
void CoreCmd_Get_0100(void * p1, s32 p2);
void * CoreCmd_Stub_0101(void * p1);
void * CoreCmd_Get_0102(s32 p1, s32 p2);
void CoreCmd_Get_0103(void * p1, s32 p2);
void CoreCmd_Update_0104(void * p1);
void CoreCmd_Step_0105(void * p1);
void CoreCmd_Update_0106(void);
void CoreCmd_Update_0107(void * p1, s32 p2);
void CoreCmd_Get_0108(void * p1);

/* core/mission_launch_clock_tick */
void CoreCmd_Update_0109(void * p1, void * p2, s32 p3, s32 p4, s32 p5, s32 p6);
void CoreCmd_Update_0110(void * p1, s32 p2, s32 p3, s32 p4, s32 p5);
void CoreCmd_Update_0111(void);
void CoreCmd_Update_0112(void * p1, void * p2);
s32 CoreCmd_Get_0113(void);
s32 CoreCmd_Get_0114(void);
void CoreCmd_Update_0115(s32 p1);
void CoreCmd_Update_0116(void);
void CoreCmd_Calc_0117(void * p1);

/* core/model_bytecode_draw_batch */
void CoreCtx_Update_0001(void);
void CoreCtx_Update_0002(void * p1, f32 p2);
void CoreCtx_Update_0003(void * p1, s32 p2, s32 p3);
void CoreCtx_Update_0004(void * p1, s32 p2, s32 p3, s32 p4, void * p5, s32 p6, s32 p7);
void CoreCtx_Update_0005(void);

/* core/draw_bucket_model_flush */
void CoreCtx_Update_0006(u16 p1);
void CoreCtx_Update_0007(s32 p1, void * p2, s32 p3, s32 p4, s32 p5, void * p6, s32 p7);
void CoreCtx_Update_0008(void * p1, s32 p2, s32 p3, s32 p4, void * p5, s32 p6, s32 p7);
void CoreCtx_Update_0009(void * p1, void * p2);
void CoreCtx_Update_0010(void * p1, void * p2);
void CoreCtx_Update_0011(void * p1, void * p2);
void CoreCtx_Update_0012(void * p1, f32 p2);
void CoreCtx_Update_0013(void);
void SwarmGlobals_ClearIndices(void);
void SwarmGlobals_ResetState(void);
void CoreCtx_Update_0014(void);
void CoreCtx_Update_0015(void * p1, s32 p2, s32 p3, s32 p4, s32 p5, s32 p6, s32 p7);
void CoreCtx_Update_0016(s32 p1, s32 p2, s32 p3, s32 p4, s32 p5);
void CoreCtx_Update_0017(s32 p1, s32 p2, s32 p3, s32 p4, s32 p5);
void CoreCtx_Update_0018(void * p1, s32 p2, void * p3, s32 p4, s32 p5, s32 p6, void * p7, s32 p8, s32 p9);
void CoreCtx_Update_0019(void * p1);

/* core/aabb_affine_matrix_math */
s32 CoreCtx_Update_0020(void * p1);
void CoreCtx_Calc_0021(void * p1, void * p2, void * p3);
void CoreCtx_Calc_0022(void * p1, void * p2);
void CoreCtx_Calc_0023(void * p1, void * p2, void * p3);
void CoreCtx_Calc_0024(void * p1, void * p2, void * p3);
void CoreCtx_Calc_0025(void * p1, void * p2);

/* core/fixed_float_mtx_slerp */
void CoreCtx_Calc_0026(void * p1, void * p2);
void CoreCtx_Calc_0027(void * p1, void * p2);
void CoreCtx_Calc_0028(void * p1, void * p2);
void CoreCtx_Update_0029(void * p1, f32 p2, void * p3, void * p4);
void CoreCtx_Update_0030(void * p1, f32 p2, void * p3, void * p4);
void CoreCtx_Update_0031(void * p1, void * p2, f32 p3);

/* core/intrusive_list_rnc_load */
void ListHead_Init(SwarmListHeader *list, u32 next_offset, u32 prev_offset);
void CoreList_Get_0001(void * p1, s32 p2);
void CoreList_Get_0002(void * p1, s32 p2);
void CoreList_Get_0003(void * p1, s32 p2, s32 p3);
void CoreList_Get_0004(void * p1, s32 p2, s32 p3);
void ListHead_Remove(SwarmListHeader *list, void *node);
void CoreList_Get_0005(void * p1);
void CoreList_Get_0006(void * p1);
void CoreList_Get_0007(void * p1);
void CoreList_Get_0008(void * p1, s32 p2);
void CoreList_Get_0009(void * p1, s32 p2);
s32 CoreList_Update_0010(void * p1);
void CoreList_Get_0011(void * p1);
s32 CoreList_Get_0012(void * p1, s32 p2);
s32 CoreList_Get_0013(void);
void CoreList_Update_0014(void * p1, void * p2);
s32 CoreList_Update_0015(void * p1, s32 p2);

/* core/rnc_decompression_watch */
void CoreList_Update_0016(s32 p1, s32 p2, s32 p3, s32 p4);
void CoreList_Update_0017(s32 p1);
s32 CoreList_Update_0018(void);
void CoreList_Update_0019(void);
void CoreList_Get_0020(void);
void CoreList_Update_0021(s32 p1, s32 p2, s32 p3, u8 p4);
s32 CoreList_Get_0022(s32 p1, s32 p2);
void CoreList_Step_0023(s32 p1, s32 p2, s32 p3, s32 p4, s32 p5, s32 p6, s32 p7, s32 p8, s32 p9, s32 p10, s32 p11, s32 p12);

/* core/offset_table_mutex_rnc */
s32 CoreTable_Update_0001(const void *p1, void *p2);
s32 CoreTable_Update_0002(void *p1);
void *SwarmOffsetTable_GetEntry(SwarmOffsetTable *table, s32 index);
void * CoreTable_Get_0003(s32 p1, s32 p2, void * p3);
u32 SwarmOffsetTable_GetEntrySize(const SwarmOffsetTable *table, s32 index);
void * CoreTable_Get_0004(s32 p1, s32 p2, s32 p3);
void *SwarmOffsetTable_GetEntryWithSize(const SwarmOffsetTable *table, void *base_data, s32 index, u32 *out_size);
void * CoreTable_Get_0005(s32 p1, s32 p2, void * p3);
void CoreTable_Get_0006(void * p1, void * p2, void * p3);
void * CoreTable_Get_0007(void * p1);
void CoreTable_Get_0008(void * p1, void * p2, void * p3);
s32 CoreTable_Get_0009(s32 p1, s32 p2);
void CoreTable_Update_0010(void * p1, void * p2, s32 p3);
void CoreTable_Update_0011(void * p1);
void CoreTable_Update_0012(void * p1);
void CoreTable_Update_0013(s32 p1, s32 p2);

/* core/task_scheduler_pi_heap */
s32 CoreTable_Update_0014(void * p1, void * p2);
s32 CoreTable_Update_0015(s32 p1, void * p2, s32 p3);
void CoreTable_Update_0016(void * p1);
void CoreTable_Update_0017(void * p1);
void CoreTable_Update_0018(void * p1, s32 p2);
void CoreTable_Update_0019(void * p1, s32 p2, u32 p3, s32 p4);
void CoreTable_Update_0020(void * p1, s32 p2, u32 p3, s32 p4, s32 p5, s32 p6, s32 p7);
void CoreTable_Update_0021(void * p1);
s32 CoreTable_Update_0022(s32 p1);
void CoreTable_Update_0023(s32 p1, void * p2);
void CoreTable_Update_0024(void);
u32 CoreTable_Get_0025(void * p1, void * p2, s32 p3);
void CoreTable_Get_0026(void * p1);
void CoreTable_Get_0027(void * p1, void * p2, s32 p3);
u32 CoreTable_Get_0028(void * p1, s32 p2);
s32 CoreTable_Get_0029(void * p1, u32 p2);

/* core/heap_free_cache_hash */
void * CoreTable_Get_0030(void * p1, void * p2);
s32 CoreTable_Get_0031(void * p1, void * p2, void * p3);
void CoreTable_Update_0032(s32 p1);
void * CoreTable_Get_0033(u32 p1, s32 p2);
void CoreTable_Get_0034(u32 p1);
s32 CoreTable_Get_0035(s32 p1);
s32 CoreTable_Get_0036(void);
void CoreTable_Update_0037(s32 p1);
void CoreTable_Update_0038(void);
s32 CoreTable_Update_0039(s32 p1);
s32 CoreTable_Update_0040(s32 p1);

/* math/vec_arith_orient_quat */
void Math_Update_0001(void * p1, void * p2, f32 p3);
void Math_Update_0002(void * p1, void * p2, f32 p3);
void Math_Update_0003(void * p1, void * p2, f32 p3);
s32 Math_Update_0004(void * p1, void * p2);
f32 Math_Update_0005(void * p1);
void Math_Calc_0006(void * p1, void * p2, void * p3);
void Math_Calc_0007(void * p1, void * p2, void * p3);
void Math_Calc_0008(void * p1, void * p2, f32 p3);
void Math_Calc_0009(void * p1, f32 p2, void * p3, void * p4);
void Math_Calc_0010(void * p1, void * p2, void * p3);
void Math_Update_0011(void * p1);
void Math_Calc_0012(void * p1, void * p2, void * p3, f32 p4);
void Math_Calc_0013(void * p1, void * p2, void * p3);
void * Math_Update_0014(void * p1, void * p2, void * p3, void * p4);
void * Math_Update_0015(void * p1, void * p2, void * p3);
s32 Math_Update_0016(void * p1, f32 p2);

/* math/vec_norms_basis_mtx */
f32 Math_Update_0017(void * p1);
f32 Math_Update_0018(void * p1, void * p2);
void Math_Update_0019(void * p1, f32 p2);
void Math_Calc_0020(void * p1);
void Math_Calc_0021(void * p1);
void Math_Calc_0022(void * p1, void * p2, void * p3);
void Math_Calc_0023(void * p1, void * p2, void * p3, s32 p4);
void Math_Calc_0024(void * p1, void * p2, void * p3);
void Math_Calc_0025(void * p1, void * p2, void * p3);
void Math_Calc_0026(void * p1, void * p2, void * p3);
void Math_Calc_0027(void * p1, s32 p2, s32 p3, s32 p4);
void Math_Calc_0028(void * p1, s32 p2, s32 p3, s32 p4);
void Math_Update_0029(void * p1, s32 p2, f32 p3, f32 p4, f32 p5);
void Math_Update_0030(void * p1, s32 p2, s32 p3, s32 p4);
void Math_Calc_0031(void * p1, void * p2);
void Math_Update_0032(void * p1, void * p2);

/* math/row_major_mtx_transforms */
void Math_Calc_0033(void * p1, void * p2);
void Math_Update_0034(void * p1, void * p2);
void Math_Calc_0035(void * p1, f32 p2, f32 p3, f32 p4);
void Math_Calc_0036(void * p1, f32 p2, f32 p3, f32 p4);
void Math_Calc_0037(void * p1, f32 p2, f32 p3, f32 p4);
void Math_Calc_0038(void * p1, f32 p2, f32 p3, f32 p4);
void Math_Update_0039(void * p1, s32 p2);
void Math_Update_0040(void * p1, s32 p2);
void Math_Update_0041(void * p1, s32 p2);
void Math_Update_0042(void * p1, s32 p2);
void Math_Update_0043(void * p1, s32 p2);
void Math_Update_0044(void * p1, s32 p2);
void Math_Update_0045(void * p1, s32 p2);
void Math_Update_0046(void * p1, s32 p2);
void Math_Update_0047(void * p1, s32 p2);
void Math_Calc_0048(void * p1);

/* math/angle_quat_slerp_prng */
f32 Math_Update_0049(f32 p1, f32 p2, f32 p3);
f32 Math_Update_0050(f32 p1, f32 p2);
void Math_Calc_0051(void * p1);
void Math_Calc_0052(void * p1, void * p2, void * p3);
void Math_Update_0053(void * p1);
void Math_Calc_0054(void * p1, void * p2);
void Math_Update_0055(void * p1, void * p2);
s32 Math_Update_0056(void);
s32 Math_Update_0057(void);
f32 Math_Update_0058(f32 p1);
f32 Math_Calc_0059(f32 p1);
f32 Math_Calc_0060(f32 p1, f32 p2, f32 p3);
f32 Math_Calc_0061(f32 p1, f32 p2);
f32 Math_Calc_0062(f32 p1, f32 p2, f32 p3);
void Math_Calc_0063(void * p1, f32 p2, f32 p3);
f32 Math_Update_0064(f32 p1, f32 p2);

/* math/plane_hsv_force_field */
void Math_Update_0065(void * p1);
void Math_Update_0066(void * p1);
s32 Math_Calc_0067(void * p1, void * p2, void * p3);
s32 Math_Calc_0068(s32 p1, s32 p2);
void *Math_Calc_0069(void * p1, f32 p2, f32 p3, f32 p4);
void Math_Update_0070(void * p1, void * p2);
s32 Math_Update_0071(void * p1, f32 p2, f32 p3, f32 p4, void * p5, void * p6);
s32 Math_Update_0072(void * p1, f32 p2, f32 p3, f32 p4, f32 p5, f32 p6, f32 p7, void * p8, s32 p9, void * p10);
void Math_Update_0073(void * p1, s32 p2, void * p3, s32 p4, s32 p5, s32 p6);
void Math_Update_0074(void * p1, void * p2);
void Math_Update_0075(void * p1, s32 p2, s32 p3, s32 p4);

/* math/spatial_region_bbox_query */
s32 Math_Update_0076(void * p1, s32 p2, void * p3);

/* menu/frontend_state_fade_pak */
void Menu_Update_0001(s32 p1, s32 p2, s32 p3);
void Menu_Get_0002(void * p1);
void Menu_Update_0003(void * p1);
void Menu_Update_0004(void * p1, s32 p2);
void Menu_Get_0005(void * p1, s32 p2);
void Menu_Update_0006(void * p1);
s32 Menu_Calc_0007(void * p1, f32 p2, s32 p3, s32 p4);
void Menu_Update_0008(s32 p1, s32 p2);
void Menu_Update_0009(void * p1, s32 p2);
void Menu_Update_0010(void * p1);
void Menu_Update_0011(void * p1);
void Menu_Update_0012(void * p1);
void Menu_Update_0013(void * p1);
void Menu_Update_0014(void * p1);
void Menu_Update_0015(void * p1);
void Menu_Update_0016(void * p1);

/* menu/frontend_boot_attract */
void Menu_Update_0017(void * p1);
void Menu_Update_0018(void * p1);
void Menu_Update_0019(void * p1);
void Menu_Update_0020(void * p1);
void Menu_Update_0021(void * p1);
void Menu_Update_0022(void);
void Menu_Update_0023(void * p1);
void Menu_Update_0024(void * p1);
void Menu_Stub_0025(void);
void Menu_Update_0026(void * p1);
void Menu_Update_0027(void * p1);
void Menu_Stub_0028(void);
void Menu_Stub_0029(void);
void Menu_Stub_0030(void);
void Menu_Update_0031(void);
void Menu_Update_0032(void * p1);

/* menu/frontend_title_demo */
void Menu_Update_0033(void * p1);
void Menu_Update_0034(void * p1);
void Menu_Update_0035(void * p1);
void Menu_Update_0036(void * p1);
s32 Menu_Get_0037(void);
void Menu_Update_0038(void * p1);
void Menu_Update_0039(void * p1);
void Menu_Stub_0040(void);
void Menu_Stub_0041(void);
void Menu_Stub_0042(void);
void Menu_Stub_0043(void);
void Menu_Update_0044(void * p1);
void Menu_Update_0045(void * p1);
void Menu_Update_0046(s32 p1);
void Menu_Update_0047(void * p1);
void Menu_Update_0048(void * p1);

/* menu/frontend_entry_credits */
void Menu_Update_0049(void * p1);
void Menu_Update_0050(void * p1);
void Menu_Stub_0051(void);
void Menu_Stub_0052(void);
void Menu_Stub_0053(void);
void Menu_Stub_0054(void);
void Menu_Update_0055(void * p1, s32 p2);
void Menu_Update_0056(void * p1);
void Menu_Update_0057(void);
void Menu_Update_0058(void * p1);
void Menu_Update_0059(s32 p1);
void Menu_Update_0060(void);
void Menu_Update_0061(void * p1);
void Menu_Update_0062(s32 p1);
void Menu_Stub_0063(void);
void Menu_Update_0064(void * p1);

/* menu/rcp_scheduler_interrupts */
void Menu_Stub_0065(void);
s32 Menu_Update_0066(void * p1);
void Menu_Update_0067(void);
s32 Menu_Stub_0068(void);
void Menu_Get_0069(void * p1);
void Menu_Update_0070(void * p1);
void Menu_Update_0071(void * p1);
void Menu_Update_0072(void * p1);
void Menu_Update_0073(void * p1);
s32 Menu_Dispatch_0074(void * p1, void * p2, void * p3, s32 p4);
void Menu_Update_0075(void * p1, void * p2, s32 p3, s32 p4, u8 p5);
void Menu_Update_0076(void * p1, void * p2, s32 p3);
void Menu_Update_0077(void * p1, s32 p2);
s32 Menu_Stub_0078(s32 p1);
void Menu_Get_0079(void * p1, void * p2);
s32 Menu_Update_0080(s32 p1);

/* menu/rcp_scheduler_crash_console */
s32 Menu_Update_0081(void * p1);
void Menu_Update_0082(void * p1, void * p2, void * p3);
void Menu_Update_0083(void * p1);
void Menu_Update_0084(void * p1);
s32 Menu_Stub_0085(s32 p1);
void Menu_Update_0086(void * p1, void * p2);
void Menu_Get_0087(s32 p1);
void Menu_Update_0088(u32 p1, void * p2, void * p3);
void Menu_Update_0089(void * p1, u32 p2, void * p3, u32 p4);
void Menu_Update_0090(void * p1, u32 p2, void * p3, u32 p4);
void Menu_Update_0091(void * p1, u32 p2, void * p3, u32 p4, void * p5, u32 p6, void * p7, u32 p8);
void Menu_Update_0092(void * p1, s32 p2, void * p3, s32 p4);

/* menu/crash_assertion_dump */
void Menu_Update_0093(void * p1);

/* menu/frustum_cull_audio_mgr */
void Hud_Update_0001(void * p1, void * p2, void * p3, void * p4, void * p5, void * p6);
void Hud_Update_0002(void * p1, void * p2, void * p3, void * p4);
f32 Hud_Calc_0003(void * p1, void * p2, void * p3);
s32 Hud_Calc_0004(void * p1, void * p2);
s32 Hud_Calc_0005(void * p1, void * p2);
void Hud_Update_0006(void * p1, s32 p2, void * p3);
void Hud_Update_0007(void);
s32 Hud_Get_0008(s32 p1);
s32 Hud_Update_0009(void * p1);
void Hud_Update_0010(void);
s32 Hud_Update_0011(s32 p1, u16 p2);
void * Hud_Update_0012(s32 p1, s32 p2);
void Hud_Update_0013(void * p1);

/* menu/audio_driver_voice_init */
void Hud_Update_0014(void * p1);
s32 Hud_Update_0015(void * p1, s32 p2);
s32 Hud_Update_0016(void * p1, s32 p2);
s32 Hud_Update_0017(void * p1, void * p2, void * p3, s16 p4, s32 p5, s32 p6, s32 p7, s32 p8);
s32 Hud_Update_0018(void * p1, s16 p2, s32 p3, s32 p4, s32 p5, s32 p6, s32 p7, s32 p8);
s32 Hud_Update_0019(void * p1, s16 p2, s32 p3, s32 p4, s32 p5, s32 p6);
void Hud_Update_0020(void * p1);
void Hud_Update_0021(s32 p1);
void Hud_Update_0022(s32 p1);
void Hud_Update_0023(s32 p1, s32 p2);
void Hud_Update_0024(s32 p1, s32 p2);
void Hud_Update_0025(s32 p1, s32 p2);
s32 Hud_Update_0026(void * p1, s16 p2, s32 p3, s32 p4, s32 p5, s32 p6, s32 p7);
s32 Hud_Update_0027(void * p1, s16 p2, s32 p3, s32 p4, s32 p5, s32 p6, s32 p7, f32 p8);
void Hud_Update_0028(void * p1);
void Hud_Stub_0029(void * p1, s32 p2);

/* menu/audio_driver_mutex_slots */
void Hud_Step_0030(void * p1, s32 p2);
void * Hud_Get_0031(void * p1, s32 p2);
void * Hud_Get_0032(void * p1, s32 p2);
void * Hud_Get_0033(void * p1, s32 p2);
void Hud_Update_0034(void * p1, s32 p2);
void Hud_Update_0035(s32 p1);
void Hud_Stub_0036(void * p1, s32 p2);
void * Hud_Stub_0037(void * p1);
void Hud_Stub_0038(void * p1, s32 p2);
void Hud_Stub_0039(void * p1, s32 p2);
void * Hud_Stub_0040(void * p1);
void Hud_Stub_0041(void * p1, s32 p2);
s32 Hud_Stub_0042(s32 p1);
void Hud_Stub_0043(void * p1, s32 p2);
s32 Hud_Update_0044(void * p1, s32 p2);
void Hud_Update_0045(s32 p1);

/* menu/audio_driver_3d_pan_fade */
void Hud_Calc_0046(void * p1, s32 p2);
void Hud_Update_0047(s32 p1);
void Hud_Update_0048(s32 p1);
void Hud_Update_0049(s32 p1);
void Hud_Get_0050(void * p1);
s32 Hud_Get_0051(s32 p1, s32 p2);
s32 Hud_Update_0052(void * p1, s16 p2, s32 p3);
void Hud_Update_0053(void * p1, s16 p2);
void Hud_Update_0054(void * p1, s16 p2);
s32 Hud_Update_0055(void * p1, void * p2, void * p3, s16 p4, s32 p5, s32 p6, s32 p7);
void * Hud_Get_0056(void * p1);
s16 Hud_Update_0057(void * p1, s32 p2);
void Hud_Update_0058(void * p1, void * p2, s32 p3);
void Hud_Update_0059(void * p1, void * p2);
void Hud_Update_0060(void * p1);
void Hud_Update_0061(void * p1);

/* menu/audio_voice_doppler_steal */
void Hud_Calc_0062(void * p1);
void Hud_Update_0063(void * p1);
void Hud_Update_0064(void * p1);
s32 Hud_Update_0065(void * p1, s16 p2, s16 p3, s16 p4, s32 p5);
void *Hud_Update_0066(void * p1, void * p2, s32 p3, s32 p4);
void Hud_Update_0067(void * p1, s32 p2);
void Hud_Calc_0068(void * p1, s32 p2, s32 p3);
void Hud_Calc_0069(void * p1, s32 p2);
s32 Hud_Update_0070(s32 p1, s16 p2);
void Hud_Update_0071(s32 p1, s16 p2);
s32 Hud_Update_0072(void * p1, s16 p2, s16 p3);
s32 Hud_Get_0073(void * p1, s32 p2);
void Hud_Update_0074(s32 p1, s16 p2);
void Hud_Get_0075(s32 p1);
void Hud_Get_0076(void * p1, void * p2, s32 p3);
void Hud_Stub_0077(void * p1, s32 p2);

/* menu/audio_voice_falloff_synth */
void Hud_Update_0078(void * p1, void * p2, s32 p3);
void Hud_Update_0079(void * p1);
void Hud_Update_0080(void * p1, s32 p2);
s32 Hud_Get_0081(void * p1, s32 p2, s32 p3);
void Hud_Update_0082(void * p1, s32 p2);
void Hud_Update_0083(void * p1, s32 p2);
void Hud_Update_0084(void * p1, s32 p2);
f32 Hud_Calc_0085(void * p1, void * p2);
f32 Hud_Calc_0086(f32 p1);
s16 Hud_Update_0087(s16 p1, s16 p2);
f32 Hud_Update_0088(s32 p1, s32 p2);
f32 Hud_Calc_0089(void * p1, void * p2);
void Hud_Update_0090(void * p1, f32 p2);
void Hud_Update_0091(void * p1, s32 p2);
void Hud_Update_0092(void * p1);
void Hud_Update_0093(void * p1);

/* menu/audio_voice_stop_music_seq */
void Hud_Update_0094(void * p1);
void Hud_Update_0095(void * p1);
void Hud_Update_0096(void * p1, void * p2);
s32 Hud_Update_0097(s32 p1, s16 p2);
void Hud_Update_0098(void * p1);
void Hud_Update_0099(void * p1, s32 p2);
void Hud_Update_0100(void * p1);
s32 Hud_Update_0101(void * p1, s32 p2);
void Hud_Calc_0102(void * p1);
void Hud_Get_0103(void * p1);
void Hud_Calc_0104(void * p1);
void Hud_Update_0105(void * p1);
s32 Hud_Update_0106(s32 p1, s32 p2);
void Hud_Update_0107(void * p1, f32 p2);
void Hud_Update_0108(void * p1);
s32 Hud_Update_0109(s32 p1);

/* menu/audio_global_voice_api */
void Hud_Update_0110(void);
s32 Hud_Update_0111(s16 p1, s32 p2, s32 p3, s32 p4, s32 p5, s32 p6, s32 p7);
s32 Hud_Update_0112(s16 p1, s32 p2, s32 p3, s32 p4, s32 p5, s32 p6);
s32 Hud_Update_0113(s16 p1, s32 p2, s32 p3, s32 p4, s32 p5, s32 p6, f32 p7);
s32 Hud_Update_0114(s16 p1);
s32 Hud_Update_0115(s32 p1, s32 p2, s32 p3, s32 p4, s32 p5);
s32 Hud_Update_0116(s32 p1);
s32 Hud_Update_0117(s32 p1);
void Hud_Update_0118(s32 p1);
void Hud_Update_0119(s32 p1);
void Hud_Update_0120(s32 p1);
void Hud_Update_0121(s32 p1);
void Hud_Update_0122(s32 p1);
void Hud_Update_0123(void);
void Hud_Update_0124(s32 p1);
void Hud_Update_0125(s32 p1);

/* menu/audio_global_mode_handles */
s32 Hud_Get_0126(void);
void Hud_Update_0127(s32 p1);
void Hud_Update_0128(void);
void Hud_Update_0129(void);
void Hud_Update_0130(void);
void Hud_Update_0131(void);
void Hud_Update_0132(void);
void Hud_Update_0133(void);
void Hud_Update_0134(s32 p1);
void Hud_Update_0135(s32 p1);
void Hud_Update_0136(f32 p1);
void Hud_Update_0137(void);
void Hud_Update_0138(void);
void Hud_Update_0139(void);
void Hud_Get_0140(void * p1);
void Hud_Stub_0141(void);

/* menu/audio_voice_pool_list */
void Hud_Update_0142(void * p1, void * p2, s32 p3);
void * Hud_Update_0143(void * p1, s32 p2, void * p3, void * p4, s32 p5);
s32 Hud_Update_0144(s32 p1, s32 p2, void * p3, s32 p4, s32 p5, void * p6);
s32 Hud_Update_0145(void * p1, s32 p2);
void Hud_Update_0146(void * p1);
void Hud_Update_0147(void * p1);
void Hud_Update_0148(void * p1);

/* mission/queen_boss_cutscene_yaw */
void MissionCore_Update_0001(void * p1, void * p2, void * p3);
void MissionCore_Update_0002(s32 p1, void * p2);
f32 MissionCore_Update_0003(void * p1, f32 p2, s32 p3, f32 p4, f32 p5);
f32 MissionCore_Update_0004(void * p1, void * p2, f32 p3, s32 p4, f32 p5);
void MissionCore_Update_0005(void * p1, s32 p2, void * p3);
void MissionCore_Update_0006(void * p1, void * p2, void * p3);
void MissionCore_Update_0007(void * p1, void * p2);
s32 MissionCore_Update_0008(void * p1, void * p2, void * p3, s32 p4);

/* mission/queen_boss_ai_steering */
void MissionCore_Update_0009(void * p1, void * p2);
void MissionCore_Update_0010(void * p1, void * p2);
void MissionCore_Update_0011(void * p1, void * p2);
void MissionCore_Update_0012(void * p1, void * p2);
void MissionCore_Update_0013(void * p1, void * p2);
void MissionCore_Update_0014(void * p1, void * p2);
void MissionCore_Update_0015(void * p1, void * p2);
void MissionCore_Stub_0016(void);
void MissionCore_Update_0017(void * p1, void * p2);
void MissionCore_Update_0018(void);
void MissionCore_Update_0019(void * p1, void * p2);
void MissionCore_Update_0020(void * p1, void * p2);
void MissionCore_Get_0021(void * p1);
void MissionCore_Stub_0022(void);
void MissionCore_Update_0023(void * p1, void * p2);
void MissionCore_Get_0024(void * p1);

/* mission/boss_state_secondary_sync */
void MissionCore_Update_0025(void * p1, void * p2);
void MissionCore_Update_0026(void * p1, void * p2);
void MissionCore_Update_0027(void * p1, void * p2);
void MissionCore_Update_0028(void * p1);
void MissionCore_Update_0029(void * p1, void * p2);
void MissionCore_Update_0030(void * p1, void * p2);
void MissionCore_Stub_0031(void);
void MissionCore_Update_0032(void * p1, void * p2);
void MissionCore_Stub_0033(void * p1);
void MissionCore_Update_0034(void * p1, void * p2);
s32 MissionCore_Update_0035(void);
s32 MissionCore_Update_0036(void);
void MissionCore_Update_0037(void);
void MissionCore_Update_0038(void * p1);
void MissionCore_Update_0039(void * p1, s32 p2, void * p3);
void MissionCore_Get_0040(void * p1);

/* mission/hive_queen_boss_controller */
void MissionCore_Update_0041(void * p1, s32 p2, s32 p3);
void MissionCore_Update_0042(void * p1, void * p2);
void MissionCore_Update_0043(void * p1, void * p2, void * p3);
void MissionCore_Update_0044(void * p1, void * p2);
void MissionCore_Update_0045(void * p1, void * p2);
void MissionCore_Update_0046(void * p1, void * p2);
void MissionCore_Update_0047(void * p1, s32 p2);
void MissionCore_Update_0048(void);
void MissionCore_Update_0049(void * p1);
void MissionCore_Update_0050(void * p1);
void MissionCore_Update_0051(void * p1, void * p2);
void MissionCore_Step_0052(void);
void MissionCore_Update_0053(void * p1);
void MissionCore_Update_0054(void * p1);
void MissionCore_Update_0055(void * p1, void * p2);
void MissionCore_Update_0056(void * p1, s32 p2);

/* mission/secondary_boss_limbs */
void MissionCore_Update_0057(void * p1, s32 p2);
void MissionCore_Update_0058(s32 p1, void * p2, void * p3);
void MissionCore_Update_0059(void * p1, void * p2);
s32 MissionCore_Update_0060(s32 p1, s32 p2);
s32 MissionCore_Calc_0061(void);
s32 MissionCore_Update_0062(s32 p1, void * p2, s32 p3, s32 p4);
void MissionCore_Update_0063(void * p1, void * p2);

/* mission/boss_target_attack_slots */
void MissionCore_Update_0064(void * p1, void * p2);
s32 MissionCore_Update_0065(void);
void MissionCore_Update_0066(void * p1, void * p2);
void MissionCore_Update_0067(void * p1, void * p2);
void MissionCore_Update_0068(void * p1, void * p2);
void MissionCore_Update_0069(void * p1, void * p2);
void MissionCore_Update_0070(s32 p1, s32 p2);
void MissionCore_Update_0071(void);
void MissionCore_Stub_0072(void);
void MissionCore_Update_0073(void);
void MissionCore_Update_0074(void * p1, void * p2);
void MissionCore_Update_0075(void * p1, void * p2);
void MissionCore_Update_0076(void * p1, void * p2);
void MissionCore_Update_0077(void * p1, void * p2);
void MissionCore_Update_0078(void * p1, void * p2);
s32 MissionCore_Get_0079(void);

/* mission/boss_phase_tier_selectors */
void MissionCore_Update_0080(void * p1, void * p2);
s32 MissionCore_Get_0081(void);
void MissionCore_Update_0082(void * p1, void * p2);
s32 MissionCore_Get_0083(void);
void MissionCore_Update_0084(void * p1, void * p2);
void MissionCore_Update_0085(void * p1);
void MissionCore_Update_0086(void * p1);
void MissionCore_Step_0087(void);
void MissionCore_Update_0088(void * p1, void * p2);
void MissionCore_Update_0089(void * p1, void * p2);
void MissionCore_Update_0090(void * p1);
void MissionCore_Update_0091(void * p1);
void MissionCore_Get_0092(void * p1);
s32 MissionCore_Update_0093(void);
s32 MissionCore_Get_0094(s32 p1);
void MissionCore_Update_0095(void * p1, s32 p2, void * p3);

/* mission/jungle_queen_boss_phases */
void MissionCore_Update_0096(void * p1, s32 p2);
s32 MissionCore_Dispatch_0097(s32 p1, s32 p2);
f32 MissionCore_Calc_0098(void);
void MissionCore_Update_0099(s32 p1, void * p2, void * p3);
f32 MissionCore_Update_0100(void);
s32 MissionCore_Update_0101(s32 p1, void * p2);

/* mission/jungle_queen_zone_scan */
void MissionCore_Update_0102(void * p1, s32 p2);
void MissionCore_Update_0103(void * p1, void * p2);
void MissionCore_Update_0104(void * p1);
void MissionCore_Update_0105(void * p1, void * p2);
void MissionCore_Update_0106(void * p1, void * p2);
void MissionCore_Update_0107(void * p1, void * p2);
void MissionCore_Update_0108(void * p1, void * p2);

/* mission/mempak_menu_repair */
s32 MissionText_Update_0001(void);
s32 MissionText_Get_0002(void * p1, void * p2);
s32 MissionText_Get_0003(void);
void MissionText_Update_0004(void * p1);
s32 MissionText_Update_0005(void);
s32 MissionText_Update_0006(void);
s32 MissionText_Update_0007(s32 p1);
s32 MissionText_Update_0008(s32 p1);
void MissionText_Get_0009(void * p1);
void MissionText_Get_0010(void * p1);
s32 MissionText_Update_0011(void * p1, s32 p2);
s32 MissionText_Update_0012(void);
s32 MissionText_Update_0013(s32 p1, void * p2, s32 p3);
void MissionText_Get_0014(u32 p1, void * p2);
void MissionText_Get_0015(u32 p1, void * p2);
void * MissionText_Get_0016(u32 p1, void * p2);

/* mission/briefing_debrief_video_mode */
s32 MissionText_Update_0017(s32 p1, void * p2, s32 p3);
void MissionText_Get_0018(void * p1);
void MissionText_Get_0019(void * p1);
void MissionText_Update_0020(void);
void MissionText_Update_0021(s32 p1, s32 p2, s32 p3, s32 p4, s32 p5, s32 p6);
void MissionText_Update_0022(void);
void MissionText_Update_0023(s32 p1);
void MissionText_Get_0024(void);
void MissionText_Update_0025(void);
s32 MissionText_Get_0026(void);
void MissionText_Update_0027(u32 p1, s32 p2, s32 p3, s32 p4, s32 p5, s32 p6);
s32 MissionText_Update_0028(void * p1, s32 p2);
s32 MissionText_Update_0029(void * p1, s32 p2);
s32 MissionText_Update_0030(void * p1, void * p2);
s32 MissionText_Dispatch_0031(s32 p1, void * p2);
s32 MissionText_Update_0032(s32 p1, void * p2, s32 p3);

/* mission/briefing_summary_awards */
s32 MissionText_Update_0033(void);
s32 MissionText_Dispatch_0034(s32 p1, s32 p2, s32 p3);
s32 MissionText_Update_0035(void);
s32 MissionText_Get_0036(s32 p1);
void MissionText_Update_0037(s32 p1, s32 p2, s32 p3, s32 p4, s32 p5, s32 p6);
void *MissionText_Update_0038(s32 p1, s32 p2, s32 p3, s32 p4, s32 p5, s32 p6);
void MissionText_Update_0039(s32 p1, s32 p2, s32 p3, s32 p4, s32 p5);
void MissionText_Update_0040(s32 p1, s32 p2, s32 p3, s32 p4, s32 p5);
void *MissionText_Update_0041(s32 p1, s32 p2, s32 p3, s32 p4, s32 p5);
void MissionText_Get_0042(void * p1, s32 p2);
void MissionText_Update_0043(s32 p1);
void MissionText_Update_0044(void);
void MissionText_Update_0045(void * p1);
s32 MissionText_Update_0046(void * p1, s32 p2);
s32 MissionText_Get_0047(void * p1, void * p2);
s32 MissionText_Get_0048(void * p1, void * p2);

/* mission/mission_status_select_ui */
s32 MissionText_Get_0049(void * p1, void * p2);
s32 MissionText_Update_0050(void * p1, void * p2);
s32 MissionText_Update_0051(void * p1, void * p2);
s32 MissionText_Update_0052(void * p1, void * p2);
s32 MissionText_Update_0053(void * p1, void * p2);
s32 MissionText_Update_0054(void * p1, void * p2);
void MissionText_Update_0055(void * p1, void * p2);
void MissionText_Update_0056(void * p1, void * p2);
void MissionText_Update_0057(void * p1, void * p2);
void MissionText_Update_0058(void * p1, void * p2);
void MissionText_Update_0059(void * p1, void * p2);
void MissionText_Update_0060(void * p1);
void MissionText_Update_0061(void * p1);
void MissionText_Update_0062(void * p1);
s32 MissionText_Update_0063(void * p1);
s32 MissionText_Get_0064(void * p1, void * p2);

/* mission/mission_map_cursor_launch */
void MissionText_Update_0065(void * p1, void * p2);
void MissionText_Update_0066(void * p1, void * p2);
s32 MissionText_Update_0067(void * p1, s32 p2);
void MissionText_Update_0068(void * p1);
void MissionText_Update_0069(void * p1);
s32 MissionText_Update_0070(void * p1, void * p2);
s32 MissionText_Update_0071(void * p1, void * p2);
s32 MissionText_Update_0072(void * p1, void * p2);
s32 MissionText_Update_0073(void * p1, void * p2);
s32 MissionText_Update_0074(void * p1, void * p2);
s32 MissionText_Update_0075(void * p1, void * p2);
s32 MissionText_Update_0076(void * p1, void * p2);
s32 MissionText_Get_0077(s32 p1, s32 p2);
void MissionText_Get_0078(void * p1);
s32 MissionText_Update_0079(void);
void MissionText_Update_0080(void * p1);

/* mission/mission_briefing_scroll_ui */
void MissionText_Update_0081(void * p1);
s32 MissionText_Update_0082(void * p1, s32 p2);
s32 MissionText_Calc_0083(void * p1, void * p2);
s32 MissionText_Calc_0084(void * p1, void * p2);
s32 MissionText_Calc_0085(void * p1, void * p2);
s32 MissionText_Calc_0086(void * p1, void * p2);
s32 MissionText_Calc_0087(void * p1, void * p2);
s32 MissionText_Calc_0088(void * p1, void * p2);
s32 MissionText_Calc_0089(void * p1, void * p2);
s32 MissionText_Get_0090(void * p1, void * p2);
s32 MissionText_Get_0091(void * p1, void * p2);
s32 MissionText_Get_0092(void * p1, void * p2);
void MissionText_Update_0093(void * p1);
void MissionText_Update_0094(void * p1);
void MissionText_Update_0095(void * p1);
s32 MissionText_Update_0096(void * p1);

/* mission/mission_summary_password_ui */
s32 MissionText_Update_0097(void * p1, void * p2);
s32 MissionText_Update_0098(void);
s32 MissionText_Update_0099(void * p1);
s32 MissionText_Update_0100(void * p1, void * p2);
s32 MissionText_Update_0101(void * p1);
s32 MissionText_Update_0102(void * p1, void * p2);
s32 MissionText_Dispatch_0103(s32 p1, s32 p2);
s32 MissionText_Get_0104(u8 p1);
s32 MissionText_Get_0105(u8 p1);
s32 MissionText_Get_0106(u8 p1);
s32 MissionText_Get_0107(u8 p1);
s32 MissionText_Get_0108(u8 p1);
s32 MissionText_Get_0109(u8 p1);

/* mission/objective_strings_mem_pool */
s32 MissionText_Get_0110(u8 p1);
s32 MissionText_Get_0111(u8 p1);
s32 MissionText_Get_0112(void);
s32 MissionText_Get_0113(void);
void MissionText_Update_0114(void * p1);
void MissionText_Get_0115(void * p1);
void MissionText_Update_0116(void * p1);
void MissionText_Get_0117(s32 p1, s32 p2);
s32 MissionText_Update_0118(s32 p1);
s32 MissionText_Dispatch_0119(s32 p1);
void MissionText_Update_0120(void);
s32 MissionText_Update_0121(s32 p1, s32 p2, s32 p3, void * p4, void * p5, void * p6, void * p7, void * p8);
s32 MissionText_Update_0122(s32 p1, s32 p2, void * p3, void * p4, void * p5, void * p6, void * p7, void * p8);

/* mission/mempak_rumble_notes_io */
s32 MissionText_Update_0123(s32 p1, s32 p2);
s32 MissionText_Update_0124(s32 p1, s32 p2, s32 p3, s32 p4, s32 p5, s32 p6);
void MissionText_Update_0125(void);
void MissionText_Update_0126(void);
void MissionText_Update_0127(s32 p1);
s32 MissionText_Get_0128(s32 p1);
s32 MissionText_Get_0129(s32 p1);
s32 MissionText_Update_0130(s32 p1, s32 p2, s32 p3, s32 p4);
s32 MissionText_Get_0131(s32 p1, void * p2);
s32 MissionText_Get_0132(s32 p1, void * p2);
s32 MissionText_Update_0133(s32 p1);
s32 MissionText_Update_0134(s32 p1);
s32 MissionText_Get_0135(s32 p1, s32 p2, void * p3);
s32 MissionText_Get_0136(s32 p1, s32 p2, void * p3);
s32 MissionText_Update_0137(s32 p1, s32 p2, void * p3);
s32 MissionText_Update_0138(s32 p1, void * p2);

/* mission/mempak_port_crc_alloc */
s32 MissionText_Get_0139(s32 p1);
s32 MissionText_Update_0140(void * p1, s32 p2);
s32 MissionText_Update_0141(void * p1, s32 p2);
s32 MissionText_Update_0142(void * p1);
s32 MissionText_Update_0143(s32 p1);
void MissionText_Get_0144(s32 p1, void * p2, s32 p3);
void MissionText_Update_0145(void * p1, void * p2, s32 p3);
s32 MissionText_Get_0146(void * p1, s32 p2);
u32 MissionText_Stub_0147(s32 p1);
s32 MissionText_Get_0148(u32 p1, s32 p2, s32 p3);
s32 MissionText_Get_0149(void);
s32 MissionText_Update_0150(void * p1, u16 p2, s32 p3, void * p4, void * p5, s32 p6, void * p7);
s32 MissionText_Update_0151(void * p1, s32 p2, s32 p3, void * p4, u8 p5, void * p6, void * p7);
void MissionText_Update_0152(void * p1, s32 p2, s32 p3, s8 p4);
s32 MissionText_Update_0153(void * p1, s32 p2, s32 p3, s32 p4, s32 p5);
s32 MissionText_Update_0154(void * p1, s32 p2, s32 p3, s32 p4, u8 p5, void * p6, s32 p7);

/* mission/mempak_pfs_checksum_state */
s32 MissionText_Update_0155(void * p1, s32 p2, s32 p3, s32 p4);
s32 MissionText_Update_0156(void * p1, s32 p2, s32 p3);

/* mission/menu_history_nine_slice */
s32 MissionScript_Update_0001(void * p1, void * p2);
s32 MissionScript_Update_0002(void * p1, void * p2, void * p3);
void MissionScript_Update_0003(s16 p1, s16 p2, s32 p3, s32 p4, f32 p5, f32 p6);
void MissionScript_Update_0004(void * p1, void * p2, s32 p3, void * p4);
s32 MissionScript_Get_0005(s32 p1);
s32 MissionScript_Get_0006(s32 p1);
s32 MissionScript_Get_0007(void * p1);
s32 MissionScript_Get_0008(void * p1);
s32 MissionScript_Update_0009(void * p1);
void MissionScript_Update_0010(void * p1, void * p2, s32 p3, void * p4);
void MissionScript_Update_0011(void * p1, void * p2, s32 p3, void * p4);
void MissionScript_Update_0012(void * p1, void * p2, s32 p3, void * p4);
void MissionScript_Update_0013(void * p1, s32 p2, s32 p3, s32 p4);
s32 MissionScript_Update_0014(s32 p1, s32 p2, s32 p3);
s32 MissionScript_Get_0015(void * p1);
f32 MissionScript_Calc_0016(s32 p1, u8 p2, s32 p3, s32 p4);

/* mission/menu_text_stack_lifecycle */
f32 MissionScript_Update_0017(void * p1, s32 p2, s32 p3);
s32 MissionScript_Get_0018(void * p1);
s32 MissionScript_Update_0019(s32 p1);
s32 MissionScript_Stub_0020(void);
void * MissionScript_Get_0021(void * p1);
s32 MissionScript_Update_0022(void * p1, s32 p2, s32 p3, s32 p4, s32 p5, s32 p6);
s32 MissionScript_Update_0023(void * p1, s32 p2, s32 p3, s32 p4, s32 p5, s32 p6);
void MissionScript_Update_0024(void * p1);
s32 MissionScript_Update_0025(void * p1, void * p2, s32 p3, s32 p4, s32 p5);
s32 MissionScript_Update_0026(void * p1, void * p2, void * p3);
s32 MissionScript_Update_0027(void * p1, void * p2, void * p3, s32 p4);
s32 MissionScript_Update_0028(void * p1, void * p2, void * p3, s32 p4);
void MissionScript_Update_0029(void * p1);
void MissionScript_Get_0030(void * p1);
s32 MissionScript_Get_0031(void * p1);
s32 MissionScript_Stub_0032(s32 p1);

/* mission/menu_item_setup_preview */
void MissionScript_Update_0033(void * p1);
f32 MissionScript_Update_0034(void *menu_item_raw, s32 scale_bits);
s32 MissionScript_Get_0035(void * p1);
void MissionScript_Get_0036(void * p1, void * p2);
void * MissionScript_Get_0037(void * p1, void * p2, void * p3, s32 p4, s32 p5);
s32 MissionScript_Get_0038(s32 p1);
f32 MissionScript_Calc_0039(void *menu_item_raw);
void MissionScript_Calc_0040(void *menu_item_raw, f32 new_value);
void MissionScript_Update_0041(void *actor_raw, void *pose_raw, void *event_desc_raw);
void MissionScript_Update_0042(void *actor_raw, void *pose_raw, void *event_desc_raw);
void MissionScript_Get_0043(void *menu_raw, void *menu_stack_raw);
void MissionScript_Get_0044(void * p1, s32 p2);
s32 MissionScript_Update_0045(s32 p1, void * p2, s32 p3, s32 p4, s32 p5, s32 p6);
void MissionScript_Update_0046(void *menu_stack_raw, void *menu_raw);
void MissionScript_Update_0047(void * p1);
void MissionScript_Update_0048(void * p1);

/* mission/char_arena_select_mp_init */
s32 MissionScript_Update_0049(s32 p1, void * p2, s32 p3);
s32 MissionScript_Calc_0050(void * p1, void * p2);
s32 MissionScript_Update_0051(void * p1);
void MissionScript_Get_0052(void * p1);
void MissionScript_Update_0053(void * p1);
s32 MissionScript_Dispatch_0054(s32 p1);
s32 MissionScript_Update_0055(void);
void MissionScript_Update_0056(void * p1);
s32 MissionScript_Get_0057(s32 p1, void * p2, void * p3);
void MissionScript_Get_0058(void * p1);
s32 MissionScript_Update_0059(void);
void MissionScript_Update_0060(void * p1, s32 p2);
void MissionScript_Calc_0061(f32 p1, s32 p2, s32 p3, s32 p4);
void MissionScript_Update_0062(void);
s32 MissionScript_Update_0063(s32 p1);
s32 MissionScript_Get_0064(void);

/* mission/mp_match_timeout_pause_ui */
void MissionScript_Step_0065(void);
s32 MissionScript_Update_0066(void);
s32 MissionScript_Update_0067(void * p1);
s32 MissionScript_Update_0068(void * p1);
s32 MissionScript_Stub_0069(void);
s32 MissionScript_Get_0070(void);
s32 MissionScript_Update_0071(void * p1);
s32 MissionScript_Get_0072(void);
s32 MissionScript_Update_0073(void * p1);
s32 MissionScript_Update_0074(void * p1, void * p2);
s32 MissionScript_Update_0075(void * p1);
s32 MissionScript_Get_0076(void * p1, void * p2);
s32 MissionScript_Update_0077(s32 p1);
s32 MissionScript_Stub_0078(void);
void MissionScript_Stub_0079(void);
void MissionScript_Stub_0080(void);

/* mission/char_select_credits_setup */
s32 MissionScript_Get_0081(void);
s32 MissionScript_Update_0082(void * p1, void * p2);
f32 MissionScript_Calc_0083(void);
void MissionScript_Update_0084(s32 p1, s32 p2, s32 p3);
s32 MissionScript_Update_0085(void * p1, void * p2, s32 p3);
void MissionScript_Update_0086(void * p1);
s32 MissionScript_Get_0087(void * p1);
s32 MissionScript_Get_0088(void * p1);
s32 MissionScript_Get_0089(void * p1);
s32 MissionScript_Get_0090(void * p1);
s32 MissionScript_Get_0091(void * p1);
s32 MissionScript_Update_0092(void);
s32 MissionScript_Calc_0093(void * p1);
s32 MissionScript_Calc_0094(void * p1);
s32 MissionScript_Calc_0095(void * p1);
s32 MissionScript_Calc_0096(void * p1);

/* mission/credits_coop_mp_handlers */
s32 MissionScript_Calc_0097(void * p1);
s32 MissionScript_Calc_0098(void * p1);
s32 MissionScript_Calc_0099(void * p1);
s32 MissionScript_Get_0100(void);
s32 MissionScript_Update_0101(void * p1);
s32 MissionScript_Update_0102(void * p1);
void MissionScript_Update_0103(s32 p1, s32 p2, s32 p3);
s32 MissionScript_Dispatch_0104(s32 p1);
s32 MissionScript_Update_0105(s32 p1);
s32 MissionScript_Update_0106(void * p1);
s32 MissionScript_Update_0107(void * p1);
s32 MissionScript_Update_0108(s32 p1);
s32 MissionScript_Update_0109(void * p1);
s32 MissionScript_Update_0110(s32 p1);
s32 MissionScript_Update_0111(void * p1);
s32 MissionScript_Get_0112(void);

/* mission/main_mode_menu_transitions */
void MissionScript_Update_0113(void * p1);
void MissionScript_Get_0114(void);
void MissionScript_Get_0115(void);
s32 MissionScript_Update_0116(void * p1);
s32 MissionScript_Update_0117(void * p1, void * p2);
void MissionScript_Update_0118(void * p1);
s32 MissionScript_Update_0119(void);
s32 MissionScript_Update_0120(void * p1);
s32 MissionScript_Update_0121(void * p1);
s32 MissionScript_Update_0122(void * p1);
s32 MissionScript_Update_0123(void * p1);
s32 MissionScript_Update_0124(void * p1);
s32 MissionScript_Update_0125(void);
s32 MissionScript_Update_0126(void * p1, void * p2);
s32 MissionScript_Update_0127(void * p1);
s32 MissionScript_Update_0128(void);

/* mission/sound_options_menu_ui */
s32 MissionScript_Get_0129(void *p1);
s32 MissionScript_Update_0130(void *p1, void *p2);
s32 MissionScript_Update_0131(void * p1);
s32 MissionScript_Update_0132(void *p1, void *p2);
s32 MissionScript_Update_0133(void * p1);
s32 MissionScript_Update_0134(void *p1, void *p2);
s32 MissionScript_Update_0135(void * p1);
s32 MissionScript_Update_0136(s32 p1, void *p2, s32 p3);
s32 MissionScript_Update_0137(void);
s32 MissionScript_Update_0138(void *p1, void *p2);
s32 MissionScript_Get_0139(void *p1);
s32 MissionScript_Update_0140(void *p1, void *p2, void *p3);
s32 MissionScript_Update_0141(void);
s32 MissionScript_Update_0142(void *p1, void *p2, void *p3);
s32 MissionScript_Update_0143(void *p1, void *p2, void *p3);
s32 MissionScript_Stub_0144(void);

/* mission/pause_rumble_cheat_cursor */
s32 MissionScript_Update_0145(s32 p1);
void MissionScript_Update_0146(s32 p1, s32 p2, s32 p3);
s32 MissionScript_Update_0147(s32 p1, s32 p2);
void MissionScript_Update_0148(s32 p1);
void MissionScript_Update_0149(void);
void MissionScript_Update_0150(void);
s32 MissionScript_Update_0151(void * p1);
s32 MissionScript_Update_0152(void);
void MissionScript_Calc_0153(void * p1);
s32 MissionScript_Update_0154(void);
s32 MissionScript_Calc_0155(void);
s32 MissionScript_Get_0156(void);
void MissionScript_Update_0157(s32 p1, void * p2, s32 p3, void * p4);
s32 MissionScript_Update_0158(void * p1);
s32 MissionScript_Stub_0159(void);
s32 MissionScript_Get_0160(void * p1);

/* mission/cheat_code_table_toggles */
s32 MissionScript_Get_0161(void);
s32 MissionScript_Update_0162(void);
s32 MissionScript_Update_0163(void);
s32 MissionScript_Get_0164(void * p1);
s32 MissionScript_Get_0165(void * p1, s32 p2, s32 p3, s32 p4);
s32 MissionScript_Get_0166(s32 p1);
s32 MissionScript_Update_0167(s32 p1);
s32 MissionScript_Get_0168(void);
s32 MissionScript_Get_0169(void * p1);
s32 MissionScript_Get_0170(void);
s32 MissionScript_Get_0171(void * p1);
s32 MissionScript_Get_0172(void);
s32 MissionScript_Get_0173(void * p1);
s32 MissionScript_Get_0174(void);
s32 MissionScript_Get_0175(void * p1);
s32 MissionScript_Get_0176(void);

/* mission/mission_password_keyboard */
s32 MissionScript_Update_0177(s32 p1);
s32 MissionScript_Get_0178(void * p1, s32 p2);
void MissionScript_Update_0179(s32 p1);
void MissionScript_Get_0180(void * p1, void * p2);
void MissionScript_Update_0181(void * p1, s32 p2);
void MissionScript_Get_0182(void * p1);
s32 MissionScript_Update_0183(void * p1, s32 p2);
void MissionScript_Update_0184(void * p1);
void MissionScript_Get_0185(void * p1, s32 p2, s16 p3, s16 p4, s32 p5, s32 p6);
s32 MissionScript_Stub_0186(void);
s32 MissionScript_Stub_0187(void);
s32 MissionScript_Update_0188(void * p1);
s32 MissionScript_Update_0189(void);
s32 MissionScript_Get_0190(void);
s32 MissionScript_Stub_0191(void);
void MissionScript_Update_0192(void);

/* mission/player_profile_defaults */
void MissionScript_Update_0193(void * p1);
void MissionScript_Update_0194(void * p1, s8 p2);
void MissionScript_Get_0195(void * p1);
void MissionScript_Get_0196(void * p1, void * p2);
s32 MissionScript_Update_0197(void * p1, void * p2);
s32 MissionScript_Update_0198(s32 p1);
void MissionScript_Step_0199(void);
s32 MissionScript_Get_0200(s32 p1);
s32 MissionScript_Update_0201(void);
s32 MissionScript_Get_0202(void * p1);
s32 MissionScript_Update_0203(void * p1);
s32 MissionScript_Get_0204(s32 p1, s32 p2);
s32 MissionScript_Update_0205(void * p1);
s32 MissionScript_Get_0206(void * p1, void * p2);
s32 MissionScript_Update_0207(void * p1);
s32 MissionScript_Get_0208(void * p1, void * p2);

/* mission/player_options_menu_ui */
s32 MissionScript_Update_0209(void * p1);
s32 MissionScript_Get_0210(void * p1, void * p2);
s32 MissionScript_Update_0211(s32 p1);
s32 MissionScript_Get_0212(void * p1);
s32 MissionScript_Update_0213(void * p1);
s32 MissionScript_Update_0214(s32 p1);
s32 MissionScript_Update_0215(void * p1);
s32 MissionScript_Update_0216(void * p1, void * p2);
s32 MissionScript_Update_0217(void * p1);
s32 MissionScript_Update_0218(void * p1, void * p2);
s32 MissionScript_Get_0219(void * p1, void * p2);
s32 MissionScript_Get_0220(void * p1);
s32 MissionScript_Update_0221(void * p1);
s32 MissionScript_Update_0222(void);
s32 MissionScript_Update_0223(s32 p1, s32 p2, s32 p3);
void MissionScript_Update_0224(void);

/* mission/mp_post_match_ranking */
s32 MissionScript_Update_0225(void);
void MissionScript_Update_0226(void);
s32 MissionScript_Get_0227(void * p1);
s32 MissionScript_Get_0228(void * p1);
s32 MissionScript_Get_0229(void * p1);
s32 MissionScript_Get_0230(void * p1);
s32 MissionScript_Get_0231(void * p1);
s32 MissionScript_Get_0232(void * p1);
s32 MissionScript_Get_0233(void * p1);
s32 MissionScript_Get_0234(void * p1);
s32 MissionScript_Get_0235(void * p1);
s32 MissionScript_Get_0236(void * p1);
s32 MissionScript_Update_0237(void * p1);
s32 MissionScript_Get_0238(void * p1);
s32 MissionScript_Get_0239(void * p1);
s32 MissionScript_Get_0240(void * p1);

/* mission/post_match_summary_pak_probe */
s32 MissionScript_Get_0241(void * p1);
s32 MissionScript_Get_0242(void * p1);
s32 MissionScript_Get_0243(void * p1);
s32 MissionScript_Get_0244(void * p1);
s32 MissionScript_Get_0245(void * p1);
s32 MissionScript_Dispatch_0246(void * p1);
s32 MissionScript_Update_0247(s32 p1);
s32 MissionScript_Update_0248(s32 p1);
s32 MissionScript_Update_0249(void * p1, void * p2, s32 p3);
s32 MissionScript_Update_0250(void * p1, void * p2, s32 p3);
s32 MissionScript_Update_0251(void * p1);
s32 MissionScript_Update_0252(void * p1, s32 p2, s32 p3);
s32 MissionScript_Dispatch_0253(s32 p1, s32 p2);
s32 MissionScript_Update_0254(void * p1);

/* mission/mempak_note_scan_dialogs */
s32 MissionScript_Update_0255(s32 p1);
void * MissionScript_Update_0256(void * p1, void * p2);
void MissionScript_Get_0257(void * p1);
void MissionScript_Get_0258(void * p1);
void MissionScript_Get_0259(void * p1);
void MissionScript_Get_0260(void * p1);
void MissionScript_Update_0261(void * p1);
void MissionScript_Update_0262(void * p1);
s32 MissionScript_Get_0263(void * p1);
s32 MissionScript_Get_0264(void * p1);
void MissionScript_Update_0265(void * p1);
void * MissionScript_Update_0266(void * p1, s32 p2);
s32 MissionScript_Update_0267(s32 p1);
s32 MissionScript_Update_0268(void * p1, s32 p2);
s32 MissionScript_Update_0269(void);
s32 MissionScript_Update_0270(void);

/* mission/mempak_slot_select_ui */
void MissionScript_Step_0271(void);
s32 MissionScript_Get_0272(void * p1);
void MissionScript_Update_0273(void);
s32 MissionScript_Update_0274(void * p1);
s32 MissionScript_Update_0275(void * p1);
s32 MissionScript_Get_0276(void);
s32 MissionScript_Update_0277(void);
s32 MissionScript_Update_0278(void * p1);
s32 MissionScript_Update_0279(void * p1);
s32 MissionScript_Update_0280(void * p1);
void * MissionScript_Update_0281(void * p1, s32 p2);
s32 MissionScript_Update_0282(void * p1, void * p2, s32 p3);

/* player/movement_freeze_state */
void PlayerMove_Calc_0001(void * p1, void * p2);
void PlayerMove_Update_0002(void * p1, void * p2);
void PlayerMove_Stub_0003(void);
void PlayerMove_Update_0004(void * p1);
void PlayerMove_Stub_0005(void);
void PlayerMove_Update_0006(void * p1);
void PlayerMove_Stub_0007(void);
void PlayerMove_Update_0008(void * p1);
void PlayerMove_Update_0009(void * p1);
void PlayerMove_Step_0010(s32 p1);
void PlayerMove_Stub_0011(void);
void PlayerMove_Update_0012(void * p1);
void PlayerMove_Update_0013(void * p1, s32 p2);
void PlayerMove_Update_0014(void * p1, s32 p2);
void PlayerMove_Update_0015(void * p1, s32 p2);
void PlayerMove_Update_0016(void * p1, s32 p2);

/* player/movement_slot_wrappers */
void PlayerMove_Update_0017(void *actor);
void PlayerMove_Update_0018(void *actor);
void PlayerMove_Update_0019(void *actor);
void PlayerMove_Update_0020(void *actor);
void PlayerMove_Update_0021(void *actor);
void PlayerMove_Update_0022(void *actor);
void PlayerMove_Update_0023(void *actor);
void PlayerMove_Update_0024(void *actor);
void PlayerMove_Update_0025(void *actor);
void PlayerMove_Update_0026(void *actor);
void PlayerMove_Update_0027(void *actor);
void PlayerMove_Update_0028(void *actor);
void PlayerMove_Update_0029(void *actor);
void PlayerMove_Update_0030(void *actor);
void PlayerMove_Update_0031(void *actor);
void PlayerMove_Update_0032(void *actor);

/* player/movement_yaw_height_ammo */
void PlayerMove_Update_0033(void * p1);
void PlayerMove_Update_0034(void * p1, void * p2);
void PlayerMove_Get_0035(void * p1);
void PlayerMove_Update_0036(void * p1, s32 p2);
void PlayerMove_Get_0037(void * p1);
void PlayerMove_Update_0038(void * p1, s32 p2);
f32 PlayerMove_Calc_0039(f32 p1);
void PlayerMove_Calc_0040(void * p1);
void PlayerMove_Calc_0041(void * p1);
void PlayerMove_Stub_0042(void);
void PlayerMove_Update_0043(void * p1, void * p2, void * p3, void * p4);
void PlayerMove_Update_0044(void * p1, void * p2);
s32 PlayerMove_Update_0045(void * p1);
void PlayerMove_Update_0046(void * p1, s32 p2, s32 p3);
void PlayerMove_Update_0047(void * p1);
s32 PlayerMove_Get_0048(s32 p1);

/* player/loadout_snapshot_hud_proj */
s32 PlayerMove_Update_0049(void * p1, void * p2);
void PlayerMove_Get_0050(void * p1);
void PlayerMove_Get_0051(void * p1);
void PlayerMove_Update_0052(void * p1, s32 p2);
f32 PlayerMove_Update_0053(void * p1, s32 p2);
s32 PlayerMove_Get_0054(void * p1);
s32 PlayerMove_Get_0055(void * p1);
void PlayerMove_Update_0056(void * p1, void * p2);
void PlayerMove_Update_0057(void * p1, void * p2, s32 p3, f32 p4, f32 p5, f32 p6, f32 p7);
void PlayerMove_Update_0058(void * p1, void * p2, s32 p3, f32 p4, f32 p5, f32 p6, f32 p7, f32 p8);
s32 PlayerMove_Get_0059(void * p1);
void PlayerMove_Update_0060(void * p1, void * p2, s32 p3, s32 p4);
void PlayerMove_Update_0061(void * p1, void * p2);
f32 PlayerMove_Update_0062(f32 p1, f32 p2, s32 p3, f32 p4);
void PlayerMove_Get_0063(void * p1, void * p2);
s32 PlayerMove_Calc_0064(void * p1, void * p2);

/* player/wheel_mount_proximity_hud */
void PlayerMove_Update_0065(void * p1, s32 p2);
s32 PlayerMove_Get_0066(void * p1, s32 p2);
s32 PlayerMove_Get_0067(s32 p1, s32 p2);
void PlayerMove_Update_0068(void * p1);
void PlayerMove_Update_0069(void * p1, void * p2);
void PlayerMove_Update_0070(void * p1, void * p2);
s32 PlayerMove_Get_0071(void);
s32 PlayerMove_Update_0072(void * p1, void * p2);
void PlayerMove_Calc_0073(void * p1);
void PlayerMove_Update_0074(void * p1, void * p2);
s32 PlayerMove_Update_0075(void);
void PlayerMove_Update_0076(void);
void PlayerMove_Get_0077(void * p1);
void PlayerMove_Update_0078(void * p1, s32 p2);
void PlayerMove_Update_0079(void * p1);
void PlayerMove_Update_0080(void * p1);

/* player/weapon_pose_first_person */
s32 PlayerMove_Get_0081(s32 p1, s32 p2);
s32 PlayerMove_Dispatch_0082(s32 p1, s32 p2, s32 p3);
u32 PlayerMove_Update_0083(void * p1);
void PlayerMove_Update_0084(void * p1, void * p2);
s32 PlayerMove_Update_0085(void * p1, void * p2);
void PlayerMove_Update_0086(void * p1, void * p2);
void PlayerMove_Update_0087(void * p1, void * p2);
void PlayerMove_Update_0088(void * p1, void * p2);
void PlayerMove_Update_0089(void);
void PlayerMove_Update_0090(void * p1, void * p2);
void PlayerMove_Update_0091(void * p1);
void PlayerMove_Update_0092(void * p1, void * p2, s32 p3);
s32 PlayerMove_Get_0093(u32 p1);
s32 PlayerMove_Stub_0094(u32 p1);
s32 PlayerMove_Update_0095(s32 p1, s32 p2, s32 p3);
void * PlayerMove_Update_0096(s32 p1, s32 p2);

/* player/tracked_slot_pool_sync */
s32 PlayerMove_Get_0097(void);
s32 PlayerMove_Update_0098(s32 p1);
void PlayerMove_Get_0099(s32 p1);
void PlayerMove_Get_0100(s32 p1);
void PlayerMove_Get_0101(void);
void PlayerMove_Update_0102(void);
void PlayerMove_Update_0103(void * p1, void * p2);
void PlayerMove_Update_0104(void * p1);
s32 PlayerMove_Get_0105(u32 p1);
s32 PlayerMove_Get_0106(s32 p1);
s32 PlayerMove_Get_0107(s32 p1);
void PlayerMove_Update_0108(void * p1, void * p2);
void PlayerMove_Update_0109(void * p1, void * p2);
void PlayerMove_Update_0110(void * p1, void * p2);
s32 PlayerMove_Update_0111(void * p1);
void PlayerMove_Calc_0112(void * p1, void * p2);

/* player/weapon_state_pose_dispatch */
void PlayerMove_Update_0113(void * p1);
void PlayerMove_Update_0114(void * p1, void * p2);
void PlayerMove_Update_0115(void * p1, void * p2);
s32 PlayerMove_Update_0116(s32 p1);
void PlayerMove_Update_0117(void * p1, void * p2);
void PlayerMove_Update_0118(void * p1, void * p2);
void PlayerMove_Get_0119(void * p1);
void PlayerMove_Step_0120(void * p1);
void PlayerMove_Update_0121(void * p1);
void PlayerMove_Update_0122(void * p1);
void PlayerMove_Update_0123(void * p1);
void PlayerMove_Update_0124(void * p1);
void PlayerMove_Update_0125(void * p1);
void PlayerMove_Update_0126(void * p1);
void PlayerMove_Update_0127(void * p1);
void PlayerMove_Update_0128(void * p1);

/* player/descriptor_bitmask_events */
void PlayerMove_Update_0129(void * p1);
void PlayerMove_Update_0130(void * p1);
void PlayerMove_Update_0131(void * p1);
void PlayerMove_Update_0132(void * p1);
void PlayerMove_Update_0133(void * p1);
void PlayerMove_Update_0134(void * p1);
void PlayerMove_Update_0135(void * p1);
void PlayerMove_Update_0136(void * p1);
void PlayerMove_Update_0137(void * p1);
void PlayerMove_Update_0138(void * p1);
void PlayerMove_Update_0139(void * p1);
void PlayerMove_Update_0140(void * p1);
void PlayerMove_Update_0141(void * p1);
void PlayerMove_Update_0142(void * p1);
void PlayerMove_Update_0143(void * p1);
void PlayerMove_Update_0144(void * p1);

/* player/anim_table_weighted_pool */
s16 PlayerMove_Update_0145(void * p1, s32 p2);
s16 PlayerMove_Update_0146(void * p1, s32 p2);
s16 PlayerMove_Update_0147(void * p1, s32 p2);
s16 PlayerMove_Update_0148(void * p1, s32 p2);
s16 PlayerMove_Update_0149(void * p1, s32 p2);
s16 PlayerMove_Update_0150(void * p1, s32 p2);
s16 PlayerMove_Update_0151(void * p1, s32 p2);
s16 PlayerMove_Update_0152(void * p1, s32 p2);
s16 PlayerMove_Update_0153(void * p1, s32 p2);
s16 PlayerMove_Update_0154(void * p1, s32 p2);
s16 PlayerMove_Update_0155(void * p1, s32 p2);
s16 PlayerMove_Update_0156(void * p1, s32 p2);
s16 PlayerMove_Update_0157(void * p1, s32 p2);
s16 PlayerMove_Update_0158(void * p1, s32 p2);
s16 PlayerMove_Update_0159(void * p1, s32 p2);
s16 PlayerMove_Update_0160(void * p1, s32 p2);

/* player/weapon_anim_table_wrappers */
void PlayerMove_Update_0161(void * p1);
void PlayerMove_Update_0162(void * p1);
void PlayerMove_Update_0163(void * p1);
void PlayerMove_Update_0164(void * p1);
void PlayerMove_Update_0165(void * p1);
s16 PlayerMove_Update_0166(void * p1, s32 p2);
s16 PlayerMove_Update_0167(void * p1, s32 p2);
s16 PlayerMove_Update_0168(void * p1, s32 p2);
s16 PlayerMove_Update_0169(void * p1, void * p2);
s16 PlayerMove_Update_0170(void * p1, void * p2);
s16 PlayerMove_Update_0171(void * p1, void * p2);
s16 PlayerMove_Update_0172(void * p1, void * p2);
s16 PlayerMove_Update_0173(void * p1, void * p2);
s16 PlayerMove_Update_0174(void * p1, void * p2);
s16 PlayerMove_Update_0175(void * p1, void * p2);
s16 PlayerMove_Update_0176(void * p1, void * p2);

/* player/descriptor_world_event_cb */
s16 PlayerMove_Update_0177(void * p1, void * p2);
s16 PlayerMove_Update_0178(void * p1, void * p2);
s16 PlayerMove_Update_0179(void * p1, void * p2);
s16 PlayerMove_Update_0180(void * p1, void * p2);
s16 PlayerMove_Update_0181(void * p1, void * p2);
s16 PlayerMove_Update_0182(void * p1, void * p2);
s16 PlayerMove_Update_0183(void * p1, void * p2);
void PlayerMove_Update_0184(void * p1);
void PlayerMove_Update_0185(void * p1);
void PlayerMove_Update_0186(void * p1);
void PlayerMove_Update_0187(void * p1);
void PlayerMove_Update_0188(void * p1);
void PlayerMove_Update_0189(void * p1);
void PlayerMove_Update_0190(void * p1);
void PlayerMove_Update_0191(void * p1);
void PlayerMove_Update_0192(void * p1);

/* player/aim_damage_alert_callbacks */
void PlayerMove_Update_0193(void * p1);
void * PlayerMove_Update_0194(void * p1);
void PlayerMove_Update_0195(void * p1);
void PlayerMove_Update_0196(void * p1);
void PlayerMove_Update_0197(void * p1, void * p2, f32 p3);
void PlayerMove_Update_0198(void * p1, void * p2, void * p3);
s32 PlayerMove_Dispatch_0199(s32 p1, s32 p2);
void PlayerMove_Update_0200(void * p1, void * p2);
void PlayerMove_Update_0201(void * p1, void * p2, void * p3);
void PlayerMove_Update_0202(void * p1, void * p2);

/* player/alert_hearing_chase_steer */
void PlayerMove_Update_0203(void * p1, void * p2);
void PlayerMove_Update_0204(s32 p1, void * p2, void * p3);
s16 PlayerMove_Update_0205(void * p1, void * p2, void * p3);
s32 PlayerMove_Dispatch_0206(void * p1, void * p2);
s32 PlayerMove_Update_0207(s32 p1, void * p2);
void PlayerMove_Update_0208(void * p1, void * p2);

/* player/turn_tracking_partner_sync */
void PlayerMove_Update_0209(void * p1, void * p2);
void PlayerMove_Update_0210(void * p1, void * p2);

/* player/weapon_anim_proximity_alert */
s32 PlayerWep_Update_0001(void * p1, void * p2);
s32 PlayerWep_Dispatch_0002(s32 p1, s32 p2);
void * PlayerWep_Stub_0003(void * p1, void * p2);
void PlayerWep_Update_0004(void * p1, void * p2, s32 p3);
void PlayerWep_Update_0005(s32 p1, void * p2);
void PlayerWep_Update_0006(s32 p1, void * p2, void * p3, s32 p4);
void PlayerWep_Stub_0007(void);
void PlayerWep_Update_0008(s32 p1, s32 p2);
void PlayerWep_Stub_0009(void);
void PlayerWep_Update_0010(void * p1, void * p2);
void PlayerWep_Update_0011(void * p1, void * p2);
void PlayerWep_Update_0012(void * p1);
void PlayerWep_Update_0013(void * p1, void * p2);
void PlayerWep_Update_0014(void * p1, void * p2);
void PlayerWep_Update_0015(void * p1, void * p2);
void PlayerWep_Update_0016(void * p1, void * p2);

/* player/weapon_cooldown_fog_tint */
void PlayerWep_Update_0017(void * p1, void * p2);
f32 PlayerWep_Calc_0018(void);
f32 PlayerWep_Update_0019(void * p1);
void PlayerWep_Update_0020(void * p1, void * p2);
f32 PlayerWep_Calc_0021(void * p1, void * p2, f32 p3, f32 p4);
void PlayerWep_Update_0022(void * p1);
s32 PlayerWep_Update_0023(void * p1, void * p2);
s32 PlayerWep_Update_0024(void * p1, void * p2);
s32 PlayerWep_Update_0025(void * p1, void * p2);
void PlayerWep_Update_0026(void * p1, void * p2, void * p3);
void PlayerWep_Update_0027(void * p1, void * p2, void * p3);
void PlayerWep_Update_0028(void * p1, void * p2);
void PlayerWep_Update_0029(void * p1, void * p2, s32 p3);
void PlayerWep_Update_0030(void * p1, void * p2);
void PlayerWep_Update_0031(s32 p1, void * p2, void * p3);
void PlayerWep_Update_0032(s32 p1);

/* player/weapon_partner_turn_timers */
void PlayerWep_Update_0033(void * p1, s32 p2);
void PlayerWep_Get_0034(void * p1);
void PlayerWep_Update_0035(s32 p1, s32 p2, void * p3);
void PlayerWep_Get_0036(void * p1, void * p2);
void PlayerWep_Get_0037(void * p1, void * p2);
void PlayerWep_Dispatch_0038(void * p1, void * p2);
void PlayerWep_Update_0039(void * p1, void * p2);
void * PlayerWep_Get_0040(void * p1);
void PlayerWep_Update_0041(void * p1, void * p2);
void PlayerWep_Update_0042(void * p1, void * p2);
void PlayerWep_Update_0043(void * p1, void * p2);
void PlayerWep_Update_0044(void * p1, void * p2);
void PlayerWep_Calc_0045(void * p1, void * p2);
void PlayerWep_Calc_0046(void * p1, void * p2);
void PlayerWep_Update_0047(void * p1, void * p2);
void PlayerWep_Update_0048(void * p1, void * p2);

/* player/hover_bobbing_radial_fx */
void PlayerWep_Stub_0049(void);
void PlayerWep_Update_0050(void * p1, void * p2);
void PlayerWep_Update_0051(void * p1, void * p2);
void PlayerWep_Update_0052(void * p1, void * p2);
void PlayerWep_Update_0053(void * p1, void * p2);
void PlayerWep_Update_0054(void * p1, void * p2);
void PlayerWep_Update_0055(void * p1, void * p2);
void PlayerWep_Stub_0056(void);
void PlayerWep_Update_0057(void * p1, void * p2);
void PlayerWep_Update_0058(void * p1, void * p2);
void PlayerWep_Update_0059(void * p1, void * p2);
void PlayerWep_Update_0060(void * p1, void * p2);
void PlayerWep_Update_0061(void * p1, void * p2);
void PlayerWep_Update_0062(void * p1, void * p2);
void PlayerWep_Update_0063(void * p1, void * p2);
void PlayerWep_Update_0064(void * p1, void * p2);

/* player/weapon_timer_weights */
void PlayerWep_Get_0065(void * p1, void * p2);
void PlayerWep_Update_0066(void * p1, void * p2);
void PlayerWep_Calc_0067(void * p1, void * p2);
void PlayerWep_Update_0068(void * p1, void * p2);
void PlayerWep_Update_0069(void * p1, void * p2);
void PlayerWep_Calc_0070(void * p1, void * p2);
void PlayerWep_Update_0071(void * p1, void * p2);
void PlayerWep_Update_0072(void * p1, void * p2);
void PlayerWep_Update_0073(void * p1, void * p2);
void PlayerWep_Update_0074(void * p1, void * p2);
void PlayerWep_Update_0075(void * p1, void * p2);
void PlayerWep_Stub_0076(void);
void PlayerWep_Update_0077(void * p1, void * p2);
s32 PlayerWep_Stub_0078(void);
s16 PlayerWep_Get_0079(void * p1);
s16 PlayerWep_Get_0080(void * p1);

/* player/weapon_fade_render_attack */
s16 PlayerWep_Get_0081(void * p1);
s16 PlayerWep_Get_0082(void * p1);
s16 PlayerWep_Get_0083(void * p1);
void PlayerWep_Update_0084(void * p1, void * p2);
void PlayerWep_Update_0085(void * p1, void * p2);
void PlayerWep_Update_0086(void * p1, void * p2);
void PlayerWep_Calc_0087(void * p1, void * p2);
void PlayerWep_Update_0088(void * p1, void * p2);
void PlayerWep_Update_0089(void * p1, void * p2);
void PlayerWep_Update_0090(void * p1, void * p2, void * p3);
void PlayerWep_Update_0091(void * p1, void * p2);
void PlayerWep_Update_0092(void * p1, void * p2);
void PlayerWep_Update_0093(void * p1);
void PlayerWep_Update_0094(void * p1, void * p2, void * p3);
void PlayerWep_Get_0095(void * p1, void * p2);
void PlayerWep_Update_0096(void * p1, void * p2);

/* player/flying_unit_rail_turret */
void PlayerWep_Update_0097(void * p1, void * p2, void * p3, void * p4, f32 p5, f32 p6);
void PlayerWep_Update_0098(void * p1, void * p2);
void PlayerWep_Update_0099(void * p1, void * p2);
void PlayerWep_Update_0100(void * p1, void * p2);
void PlayerWep_Update_0101(void * p1, void * p2);
void PlayerWep_Update_0102(void * p1, void * p2);
void PlayerWep_Update_0103(void * p1, void * p2);
void PlayerWep_Update_0104(void * p1, void * p2, s8 p3, void * p4);
s32 PlayerWep_Update_0105(void * p1, void * p2);
void PlayerWep_Get_0106(void * p1, void * p2);
void PlayerWep_Update_0107(void * p1, void * p2);
void PlayerWep_Get_0108(void * p1, void * p2);
s32 PlayerWep_Get_0109(void * p1);
void PlayerWep_Update_0110(void * p1, void * p2);
void PlayerWep_Update_0111(void * p1, void * p2);
void PlayerWep_Update_0112(void * p1, void * p2);

/* player/turret_damage_spawner_pickup */
void PlayerWep_Update_0113(void * p1, void * p2);
void PlayerWep_Update_0114(void * p1);
void PlayerWep_Update_0115(s32 p1, void * p2, s32 p3);
void PlayerWep_Update_0116(void * p1, void * p2);
void PlayerWep_Update_0117(s32 p1, void * p2);
void PlayerWep_Update_0118(void * p1, void * p2, void * p3);
s32 PlayerWep_Dispatch_0119(s32 p1, s32 p2);
void PlayerWep_Update_0120(void * p1);
void PlayerWep_Get_0121(void * p1, void * p2);
void PlayerWep_Update_0122(void * p1, void * p2);
void PlayerWep_Update_0123(s32 p1, void * p2);
void PlayerWep_Update_0124(void * p1, void * p2);
void PlayerWep_Update_0125(void * p1, void * p2);
void PlayerWep_Update_0126(void * p1, void * p2);
s32 PlayerWep_Update_0127(s32 p1);
void PlayerWep_Update_0128(s32 p1);

/* player/moving_platform_pathing */
void PlayerWep_Update_0129(void * p1);
void PlayerWep_Update_0130(s32 p1);
void PlayerWep_Update_0131(void * p1);
void PlayerWep_Update_0132(void * p1, void * p2, s32 p3, s32 p4, s32 p5, s32 p6, s32 p7);
void PlayerWep_Update_0133(void * p1, void * p2, s32 p3, s32 p4, s32 p5, s32 p6, s32 p7, s32 p8, s32 p9, s32 p10, s32 p11);
void PlayerWep_Update_0134(void * p1, void * p2, s32 p3, s32 p4, s32 p5, s32 p6, s32 p7);
s32 PlayerWep_Dispatch_0135(void * p1, void * p2);
f32 PlayerWep_Update_0136(void * p1, void * p2);
void PlayerWep_Update_0137(void * p1, void * p2);
void PlayerWep_Stub_0138(void);
s32 PlayerWep_Get_0139(void * p1, void * p2);
void PlayerWep_Update_0140(s32 p1);
void PlayerWep_Calc_0141(void * p1, void * p2);
void PlayerWep_Update_0142(void * p1, void * p2);
void PlayerWep_Update_0143(void * p1, void * p2);
void PlayerWep_Update_0144(void * p1, void * p2);

/* player/action_timed_event_gating */
void PlayerWep_Get_0145(void * p1, void * p2);
void PlayerWep_Update_0146(void * p1, void * p2);
void PlayerWep_Update_0147(void * p1, void * p2);
void PlayerWep_Update_0148(void * p1, void * p2);
void PlayerWep_Get_0149(void * p1, void * p2);
void PlayerWep_Update_0150(void * p1, void * p2);
void PlayerWep_Update_0151(void * p1, void * p2);
void PlayerWep_Update_0152(void * p1, void * p2);
void PlayerWep_Update_0153(void * p1, void * p2);
void PlayerWep_Update_0154(void * p1, void * p2);
void PlayerWep_Update_0155(void * p1);
void PlayerWep_Update_0156(void * p1);
void PlayerWep_Update_0157(void * p1);
void PlayerWep_Update_0158(void * p1);
void PlayerWep_Get_0159(void * p1);
void PlayerWep_Get_0160(void * p1, void * p2);

/* player/weapon_pose_carried_launch */
void PlayerWep_Get_0161(void * p1, void * p2);
void PlayerWep_Get_0162(void * p1);
void PlayerWep_Update_0163(void * p1, void * p2);
void PlayerWep_Update_0164(void * p1, void * p2);
f32 PlayerWep_Update_0165(void * p1, void * p2);
void * PlayerWep_Stub_0166(void * p1, void * p2);
void PlayerWep_Stub_0167(void * p1, void * p2, void * p3);
void PlayerWep_Get_0168(void * p1, void * p2);
void PlayerWep_Update_0169(void * p1, void * p2);
void PlayerWep_Update_0170(s32 p1, void * p2);
void PlayerWep_Get_0171(void * p1, void * p2);
void PlayerWep_Get_0172(void * p1, void * p2);
void PlayerWep_Step_0173(void * p1, void * p2);
s32 PlayerWep_Update_0174(s32 p1, s32 p2);
void PlayerWep_Update_0175(void * p1, void * p2);
void PlayerWep_Update_0176(void * p1, void * p2);

/* player/weapon_state_table_init */
void PlayerWep_Get_0177(void * p1, void * p2);
void PlayerWep_Update_0178(s32 p1, s32 p2);
void PlayerWep_Get_0179(void * p1, void * p2);
void PlayerWep_Update_0180(void * p1, void * p2);
void PlayerWep_Update_0181(void * p1);
void PlayerWep_Update_0182(void * p1, void * p2);
void PlayerWep_Update_0183(void * p1);
void PlayerWep_Update_0184(void * p1, void * p2);
void PlayerWep_Update_0185(void * p1);
s32 PlayerWep_Update_0186(s32 p1);
void PlayerWep_Update_0187(void * p1);
void PlayerWep_Update_0188(void * p1);

/* render/dl_impact_billboard_mtx */
void RenderDl_Update_0001(void * p1);
void RenderDl_Update_0002(void * p1);
void RenderDl_Update_0003(void * p1);
void RenderDl_Update_0004(void * p1);
void RenderDl_Update_0005(void * p1);
void RenderDl_Update_0006(void * p1);
void * RenderDl_Dispatch_0007(void * p1, s32 p2);

/* render/dl_attach_ground_shadow */
void RenderDl_Update_0008(void * p1, void * p2, void * p3);
s32 RenderDl_Dispatch_0009(void * p1, void * p2, s32 p3, f32 p4);
void RenderDl_Update_0010(void * p1);

/* render/dl_sprite_color_teardown */
s32 RenderDl_Dispatch_0011(void * p1, void * p2);
void RenderDl_Update_0012(s32 p1, void * p2, u8 p3, u8 p4, s32 p5, s32 p6, s32 p7, s32 p8, s32 p9, s32 p10, s32 p11, s32 p12, s32 p13, s32 p14, s32 p15, f64 p16);
void RenderDl_Update_0013(void * p1, void * p2);

/* render/dl_particle_table_spawn */
s32 RenderDl_Dispatch_0014(void * p1, void * p2, s32 p3, s32 p4, s32 p5, s32 p6, s32 p7, s32 p8, s32 p9, s32 p10, s32 p11, s32 p12, s32 p13, s32 p14, s32 p15, s32 p16, s32 p17, s32 p18, s32 p19);

/* render/dl_particle_pool_frustum */
void RenderDl_Update_0015(void * p1);
void RenderDl_Update_0016(void * p1, void * p2);
void RenderDl_Get_0017(void * p1, void * p2);
void * RenderDl_Get_0018(void * p1, s32 p2);
void RenderDl_Update_0019(void * p1);
void RenderDl_Update_0020(void * p1);
void RenderDl_Update_0021(void * p1);
void RenderDl_Update_0022(void * p1, s32 p2);
void RenderDl_Update_0023(void * p1, s32 p2);
void RenderDl_Update_0024(void * p1, s32 p2);
void RenderDl_Update_0025(void * p1, s32 p2);
void RenderDl_Update_0026(void * p1, void * p2);
void RenderDl_Update_0027(void * p1);
void RenderDl_Update_0028(void * p1);
void RenderDl_Update_0029(void * p1, s32 p2);
void RenderDl_Update_0030(void * p1, void * p2, s32 p3);

/* render/dl_entity_water_trail_dispatch */
void RenderDl_Update_0031(void * p1);
void RenderDl_Update_0032(void * p1);
void RenderDl_Update_0033(void * p1);
void * RenderDl_Update_0034(void * p1);
s32 RenderDl_Update_0035(void * p1);
void RenderDl_Update_0036(void * p1);
void RenderDl_Update_0037(void * p1);
void RenderDl_Update_0038(void * p1);
void RenderDl_Update_0039(void * p1, s32 p2);
void RenderDl_Update_0040(void * p1);
s32 RenderDl_Update_0041(s32 p1, s32 p2);
void RenderDl_Update_0042(void * p1, s32 p2);
void RenderDl_Update_0043(void * p1, void * p2);
s32 RenderDl_Update_0044(s32 p1);
void RenderDl_Update_0045(f32 p1);
s32 RenderDl_Update_0046(void * p1, void * p2);

/* render/ribbon_trail_node_ring */
void RenderDl_Update_0047(s32 p1, void * p2);
s32 RenderDl_Update_0048(void * p1, void * p2, void * p3);
void RenderDl_Update_0049(void * p1, void * p2, void * p3, void * p4);
void RenderDl_Update_0050(void * p1, void * p2, void * p3, f32 p4, void * p5);
s32 RenderDl_Update_0051(s32 p1, void * p2);
void RenderDl_Update_0052(void * p1, s32 p2, s32 p3, void * p4);
void RenderDl_Update_0053(void * p1, s32 p2);
void RenderDl_Update_0054(void * p1);

/* render/ribbon_trail_dl_builder */
void RenderDl_Update_0055(s32 p1, void * p2);

/* render/anim_spline_offset_decode */
f32 RenderMesh_Calc_0001(void * p1);
f32 RenderMesh_Update_0002(void * p1, f32 p2);
void RenderMesh_Get_0003(void * p1, s32 p2);
s32 RenderMesh_Update_0004(s32 p1, void * p2, s32 p3);
void RenderMesh_Update_0005(void * p1, void * p2, s32 p3);
void RenderMesh_Update_0006(s32 p1, void * p2, s32 p3);
s32 RenderMesh_Update_0007(s32 p1, s32 p2);
s32 RenderMesh_Update_0008(s32 p1, s32 p2);
void RenderMesh_Update_0009(void * p1, s32 p2, s32 p3, s32 p4, void * p5, void * p6);
void RenderMesh_Update_0010(void * p1, void * p2, void * p3, void * p4);
void RenderMesh_Update_0011(void * p1, void * p2);

/* render/anim_slot_root_motion */
void RenderMesh_Get_0012(void * p1);
void RenderMesh_Update_0013(void * p1);
s32 RenderMesh_Update_0014(void * p1);
void * RenderMesh_Update_0015(void * p1);
void * RenderMesh_Update_0016(void * p1);
s32 RenderMesh_Update_0017(void * p1);
void RenderMesh_Update_0018(void * p1, f32 p2);
s32 RenderMesh_Update_0019(s32 p1, s32 p2, s32 p3, s32 p4);
void RenderMesh_Update_0020(void * p1, s32 p2, s32 p3, void * p4, s32 p5, s32 p6, void * p7, f32 p8, f32 p9, f32 p10, f32 p11, u32 p12, f32 p13, f32 p14, f32 p15, f32 p16, f32 p17, f32 p18, s32 p19);
s16 RenderMesh_Update_0021(void * p1, s32 p2, s32 p3);
void RenderMesh_Update_0022(void * p1, s32 p2, s32 p3, s16 p4);
void RenderMesh_Update_0023(void * p1);
void RenderMesh_Update_0024(void * p1);
void RenderMesh_Update_0025(void * p1, void * p2);
void RenderMesh_Update_0026(void * p1);

/* render/mesh_fx_bone_wobble */
s32 RenderMesh_Dispatch_0027(void * p1, void * p2, f32 p3, f32 p4);
s32 RenderMesh_Update_0028(void * p1, void * p2);
void * RenderMesh_Update_0029(void * p1, void * p2, Vec3f p3, void * p4, f32 p5);
void RenderMesh_Update_0030(void * p1, void * p2, void * p3, Vec3f p4, Vec3f p5, s32 p6);
void RenderMesh_Update_0031(s32 p1, s32 p2, s32 p3);

/* render/skeletal_bone_hierarchy */
void RenderMesh_Update_0032(void * p1, void * p2, s32 p3, void * p4);

/* render/skeletal_iter_floor_fx */
s32 RenderMesh_Update_0033(void * p1, void * p2, s32 p3);

/* render/mesh_cull_shadow_hitbox */
void RenderMesh_Update_0034(void * p1, void * p2);
void RenderMesh_Update_0035(void * p1, void * p2, void * p3);
void RenderMesh_Update_0036(void * p1, void * p2, s32 p3);
s32 RenderMesh_Update_0037(void * p1, s32 p2, s32 p3, s32 p4, void * p5);
void RenderMesh_Update_0038(void * p1, void * p2);
void RenderMesh_Get_0039(void * p1, s32 p2);
void RenderMesh_Update_0040(s32 p1, void * p2);
void RenderMesh_Update_0041(void * p1, void * p2);
void RenderMesh_Update_0042(void * p1);
void RenderMesh_Stub_0043(void);
void RenderMesh_Get_0044(void * p1, s16 p2);
void RenderMesh_Get_0045(void * p1);
s32 RenderMesh_Update_0046(void * p1, s32 p2, s32 p3);
s32 RenderMesh_Update_0047(void * p1, s32 p2, s32 p3);
s16 RenderMesh_Update_0048(s32 p1, void * p2, s32 p3);
s32 RenderMesh_Update_0049(void * p1, s32 p2);

/* render/mesh_instance_shadow_mtx */
void RenderMesh_Get_0050(void * p1);
void RenderMesh_Update_0051(void * p1, void * p2, void * p3);
void RenderMesh_Update_0052(void * p1, void * p2, void * p3);
void RenderMesh_Update_0053(void * p1, void * p2, void * p3, void * p4);
void RenderMesh_Update_0054(void * p1, void * p2, s32 p3, s32 p4);
void RenderMesh_Update_0055(void * p1, void * p2, s32 p3);
void RenderMesh_Update_0056(void * p1, f32 p2, s32 p3, f32 p4, s32 p5, s32 p6);
s32 RenderMesh_Update_0057(void * p1, void * p2, s32 p3, s32 p4, s32 p5);
s32 RenderMesh_Update_0058(void * p1);
f32 RenderMesh_Calc_0059(void);
void RenderMesh_Update_0060(s32 p1);
u8 RenderMesh_Update_0061(void * p1);
f32 RenderMesh_Update_0062(void * p1);
f32 RenderMesh_Update_0063(void * p1);
s32 RenderMesh_Update_0064(void * p1);
void RenderMesh_Update_0065(void * p1);

/* render/mesh_root_motion_markers */
s32 RenderMesh_Update_0066(s32 p1, s32 p2, s32 p3);
void RenderMesh_Stub_0067(void);
void RenderMesh_Stub_0068(void);
void RenderMesh_Update_0069(s32 p1, s32 p2);
s32 RenderMesh_Update_0070(void * p1, s32 p2);

/* render/lighting_zone_fade_pass */
void RenderSet_Update_0001(void * p1, void * p2, void * p3, void * p4);
void RenderSet_Update_0002(void * p1, s32 p2, s32 p3, void * p4);
void RenderSet_Update_0003(void * p1);
void RenderSet_Update_0004(void * p1, void * p2, void * p3, void * p4);
void RenderSet_Update_0005(void * p1);
void * RenderSet_Update_0006(void * p1, s32 p2);
s32 RenderSet_Get_0007(void * p1, s32 p2);
void RenderSet_Update_0008(void * p1, s32 p2);

/* render/scene_reg_span_vis_bitset */
void RenderSet_Update_0009(s32 p1, s32 p2);
s32 RenderSet_Get_0010(void * p1, s32 p2);
u32 SwarmMeshContainer_GetSpanValue(const SwarmMeshContainer *container, s32 index);
void RenderSet_Update_0011(void * p1, void * p2, u16 p3);
void * RenderSet_Update_0012(void * p1, void * p2);
void * RenderSet_Update_0013(void * p1, s32 p2);
void * RenderSet_Update_0014(void * p1, s32 p2);
void * RenderSet_Update_0015(void * p1);
void RenderSet_Update_0016(void * p1, s32 p2, s32 p3, s32 p4);
void RenderSet_Stub_0017(void);
void RenderSet_Update_0018(void * p1, s32 p2, s32 p3);
s32 RenderSet_Update_0019(void * p1, s32 p2);
void RenderSet_Update_0020(void * p1, s32 p2, s32 p3, s32 p4);
void RenderSet_Update_0021(void * p1, s32 p2, s32 p3, s32 p4);
void RenderSet_Update_0022(void * p1, void * p2, s32 p3);
s32 RenderSet_Update_0023(void * p1, void * p2);

/* render/scene_reg_refcount_assets */
void RenderSet_Update_0024(void * p1, s32 p2, s32 p3, s32 p4);
void RenderSet_Update_0025(void * p1, void * p2, s32 p3);
s32 RenderSet_Update_0026(void * p1, void * p2);
u8 RenderSet_Update_0027(void * p1, s32 p2);
void RenderSet_Update_0028(void * p1, s32 p2);
s32 RenderSet_Update_0029(void * p1, s32 p2);
void RenderSet_Update_0030(void * p1, void * p2, s32 p3);
s32 RenderSet_Update_0031(void * p1, void * p2);
s32 RenderSet_Update_0032(void * p1, s32 p2, s32 p3, s32 p4);
void * RenderSet_Update_0033(void * p1, s32 p2, s32 p3, s32 p4);
void RenderSet_Update_0034(void * p1, s32 p2, void * p3, void * p4);
s32 RenderSet_Update_0035(void * p1, s32 p2);
void RenderSet_Update_0036(void * p1, void * p2, void * p3, void * p4);
void RenderSet_Update_0037(void * p1, const void * p2, void * p3, void * p4);
void RenderSet_Update_0038(void * p1, s32 p2);
s32 RenderSet_Get_0039(void * p1, s32 p2);

/* render/scene_reg_effect_lists */
void RenderSet_Get_0040(void * p1);
void RenderSet_Update_0041(void * p1, void * p2);
void RenderSet_Update_0042(void * p1);
void RenderSet_Update_0043(void * p1, s32 p2, void * p3);
void RenderSet_Get_0044(void * p1, s32 p2);
void RenderSet_Get_0045(void * p1, s32 p2);
void RenderSet_Update_0046(void * p1, void * p2);
void * RenderSet_Calc_0047(void * p1, void * p2, s32 p3, s32 p4, s32 p5);
s32 RenderSet_Update_0048(void * p1, void * p2);
s32 RenderSet_Calc_0049(void * p1, void * p2);
s32 RenderSet_Calc_0050(void * p1, void * p2);
s32 RenderSet_Get_0051(s32 p1, s32 p2);
void RenderSet_Get_0052(void * p1, s32 p2);
void RenderSet_Update_0053(void * p1, s32 p2, s32 p3);
void RenderSet_Update_0054(void * p1, s32 p2, s32 p3);
void RenderSet_Update_0055(void * p1);

/* render/scene_reg_world_updates */
void RenderSet_Update_0056(void * p1);
void RenderSet_Update_0057(void * p1);
s32 RenderSet_Get_0058(void * p1, s16 p2);
void RenderSet_Update_0059(void * p1, s32 p2, u32 p3, s32 p4, s32 p5, s32 p6, f32 p7, f32 p8);
s32 RenderSet_Update_0060(void * p1, u16 p2);
s32 RenderSet_Update_0061(void * p1, s32 p2, s32 p3);

/* render/light_shadow_planar_quads */
void RenderLight_Update_0001(void * p1);
void RenderLight_Calc_0002(void * p1);
void RenderLight_Get_0003(void * p1, void * p2);
s8 RenderLight_Update_0004(void * p1, void * p2);
void RenderLight_Update_0005(void * p1);
s32 RenderLight_Update_0006(void * p1, void * p2);
s32 RenderLight_Update_0007(void * p1, void * p2, void * p3);
s32 RenderLight_Update_0008(void * p1, void * p2, void * p3, void * p4);
s32 RenderLight_Update_0009(void * p1, void * p2, void * p3, s32 p4);
s32 RenderLight_Update_0010(void * p1, s32 p2, s32 p3, s32 p4);
s32 RenderLight_Calc_0011(void * p1, f32 p2, f32 p3);
f32 RenderLight_Calc_0012(void * p1, f32 p2, f32 p3);
void RenderLight_Update_0013(s32 p1, s32 p2);
void RenderLight_Update_0014(void * p1, void * p2);
void RenderLight_Update_0015(void * p1, void * p2);
void RenderLight_Update_0016(void * p1, void * p2);

/* render/box_quad_world_raycast */
void RenderLight_Update_0017(void * p1, void * p2);
void RenderLight_Update_0018(void * p1, void * p2);
void RenderLight_Update_0019(void * p1, void * p2);
void RenderLight_Calc_0020(void * p1, void * p2, f32 p3);
s32 RenderLight_Calc_0021(void * p1, void * p2);
s32 RenderLight_Update_0022(void * p1, void * p2, void * p3);
void RenderLight_Update_0023(void * p1);
void RenderLight_Update_0024(void * p1, void * p2);
void RenderLight_Update_0025(void * p1, void * p2);
void RenderLight_Get_0026(void * p1, void * p2);
s32 RenderLight_Calc_0027(void * p1, void * p2);
void RenderLight_Update_0028(void * p1);
void RenderLight_Update_0029(void * p1, f32 p2, f32 p3, f32 p4, f32 p5, f32 p6, f32 p7, f32 p8, f32 p9, f32 p10);
void RenderLight_Update_0030(void * p1, void * p2, void * p3);

/* render/swept_quad_pickup_probe */
void RenderLight_Update_0031(void * p1, void * p2);
void RenderLight_Update_0032(void * p1, void * p2, void * p3);
void RenderLight_Update_0033(void * p1);
void RenderLight_Update_0034(void * p1, void * p2);
s32 RenderLight_Get_0035(void * p1, void * p2, s32 p3);
s32 RenderLight_Update_0036(void * p1, void * p2);
s32 RenderLight_Update_0037(void * p1, void * p2);
s32 RenderLight_Get_0038(s32 p1);
s32 RenderLight_Get_0039(void * p1, void * p2);
void RenderLight_Update_0040(void * p1, void * p2);
s32 RenderLight_Update_0041(void * p1, void * p2);
s32 RenderLight_Update_0042(void * p1, void * p2);
s32 RenderLight_Update_0043(void * p1, void * p2);

/* render/ray_obb_sort_flash */
s32 RenderLight_Update_0044(void * p1, void * p2);
void RenderLight_Update_0045(void * p1, void * p2, s16 p3);
s32 RenderLight_Update_0046(s32 p1, s32 p2, s32 p3);
s32 RenderLight_Dispatch_0047(void * p1, void * p2, void * p3, s32 p4, void * p5, void * p6, s32 p7);
void RenderLight_Update_0048(void * p1, void * p2, s32 p3, void * p4);
void RenderLight_Update_0049(void * p1);
void RenderLight_Get_0050(void * p1, void * p2);
s32 RenderLight_Calc_0051(s32 p1, s32 p2);

/* render/poly_sweep_ray_trace */
void RenderLight_Update_0052(void * p1);
s32 RenderLight_Update_0053(s32 p1);
s32 RenderLight_Update_0054(s32 p1);

/* render/particle_ribbon_screen_blend */
void RenderFx_Update_0001(s32 p1, void * p2);
s32 RenderFx_Dispatch_0002(void * p1, void * p2, void * p3);
void RenderFx_Update_0003(void * p1, void * p2);
void RenderFx_Update_0004(void * p1, void * p2, s32 p3);
void RenderFx_Update_0005(void * p1, s32 p2);
s32 RenderFx_Dispatch_0006(s32 p1);
void RenderFx_Calc_0007(void);
s32 RenderFx_Update_0008(s32 p1, s32 p2, s32 p3, s32 p4);

/* render/particle_quad_billboard */
void RenderFx_Update_0009(void * p1);
void RenderFx_Update_0010(void * p1);
s32 RenderFx_Get_0011(void * p1, s32 p2);
void RenderFx_Get_0012(void * p1);
s32 RenderFx_Update_0013(s32 p1, s32 p2);
void RenderFx_Update_0014(s32 p1, void * p2, void * p3);
void RenderFx_Update_0015(void * p1, s32 p2, s32 p3);
void RenderFx_Update_0016(void * p1, void * p2, s32 p3);
void RenderFx_Calc_0017(void * p1, s32 p2);
void RenderFx_Step_0018(void * p1, s32 p2);
void RenderFx_Calc_0019(void * p1);
void RenderFx_Update_0020(void * p1, s32 p2, s32 p3, s32 p4, f32 p5);
s32 RenderFx_Update_0021(void * p1, s32 p2, s32 p3, s32 p4, s32 p5, s32 p6, s32 p7, s32 p8, s32 p9);
void RenderFx_Update_0022(void * p1, s32 p2);
void RenderFx_Update_0023(void * p1);
void RenderFx_Update_0024(void * p1);

/* render/particle_trail_broadcast */
void RenderFx_Update_0025(void * p1, void * p2, void * p3);
void RenderFx_Calc_0026(void * p1);
void RenderFx_Update_0027(void * p1, void * p2);
void RenderFx_Update_0028(s32 p1, void * p2, s32 p3);
void RenderFx_Update_0029(s32 p1, void * p2, s32 p3, s32 p4);
void RenderFx_Update_0030(void * p1, s32 p2);
void RenderFx_Get_0031(s32 p1, s32 p2, s32 p3, s32 p4, f32 p5, f32 p6, f32 p7, s32 p8, s32 p9);
s32 RenderFx_Dispatch_0032(void * p1, void * p2);
void RenderFx_Update_0033(void * p1, void * p2, s32 p3, f32 p4, f32 p5, f32 p6, s32 p7, s32 p8, s32 p9, s32 p10, u32 p11);
void RenderFx_Get_0034(s32 p1, s32 p2, s32 p3, s32 p4, s32 p5, s32 p6, s32 p7, s32 p8);
void RenderFx_Get_0035(s32 p1, s32 p2, s32 p3, s32 p4, s32 p5, s32 p6, s32 p7, s32 p8);
void RenderFx_Update_0036(void * p1, s32 p2, s32 p3, s32 p4, s32 p5);
void RenderFx_Update_0037(void * p1, void * p2, s32 p3, s32 p4, s32 p5, s32 p6, s16 p7);
void RenderFx_Stub_0038(s32 p1);
void RenderFx_Dispatch_0039(void * p1, void * p2, s32 p3, s32 p4, s32 p5, s32 p6, s32 p7);

/* render/particle_impulse_attenuation */
void RenderFx_Update_0040(void * p1, void * p2, s32 p3, s32 p4, s32 p5, s32 p6);
f32 RenderFx_Update_0041(void * p1);
f32 RenderFx_Update_0042(void * p1, void * p2, s32 p3, f32 p4, s32 p5, f32 p6, s32 p7, s32 p8, void * p9);
void RenderFx_Update_0043(void * p1, s32 p2, f32 p3, s32 p4, f32 p5, f32 p6, f32 p7, s32 p8);
void RenderFx_Update_0044(void * p1, void * p2, s32 p3, s32 p4, s32 p5, s32 p6, f32 p7, f32 p8, f32 p9, s32 p10, s32 p11, s32 p12);
void RenderFx_Update_0045(void * p1, void * p2, s32 p3, f32 p4, f32 p5, f32 p6, s32 p7, s32 p8);
void RenderFx_Update_0046(void * p1, void * p2, s32 p3, f32 p4, f32 p5, f32 p6, s32 p7, s32 p8);
void RenderFx_Update_0047(void * p1, void * p2, s32 p3, f32 p4, f32 p5, f32 p6, s32 p7, s32 p8);
void RenderFx_Stub_0048(s32 p1);
void RenderFx_Update_0049(void * p1, void * p2, s32 p3, s32 p4, s32 p5, s32 p6);
void RenderFx_Update_0050(void * p1, void * p2, s32 p3, s32 p4, s32 p5, s32 p6);
void RenderFx_Update_0051(void * p1, void * p2, s32 p3, f32 p4, f32 p5, f32 p6, u32 p7, u32 p8);
void RenderFx_Stub_0052(s32 p1);
void RenderFx_Update_0053(void * p1, void * p2, s32 p3, s32 p4, s32 p5, s32 p6, s32 p7);
void RenderFx_Update_0054(void * p1, void * p2, s32 p3, s32 p4, s32 p5, s32 p6, s32 p7, s32 p8);
void RenderFx_Update_0055(void * p1, void * p2, s32 p3, s32 p4, s32 p5, s32 p6, s32 p7, s32 p8);

/* render/particle_decal_alert_events */
void RenderFx_Update_0056(void * p1, void * p2, s32 p3, f32 p4, f32 p5, f32 p6, s32 p7);
void RenderFx_Update_0057(void * p1, void * p2, s32 p3, f32 p4, f32 p5, f32 p6, s32 p7, s32 p8);
void RenderFx_Update_0058(void * p1, void * p2, s32 p3, f32 p4, f32 p5, f32 p6, s32 p7, s32 p8);
void RenderFx_Update_0059(void * p1, void * p2, s32 p3, f32 p4, f32 p5, f32 p6, s32 p7, s32 p8);
void RenderFx_Update_0060(void * p1, void * p2, s32 p3, f32 p4, f32 p5, f32 p6, s32 p7, s32 p8);
void RenderFx_Update_0061(void * p1, void * p2, s32 p3, f32 p4, f32 p5, f32 p6, s32 p7, s32 p8);
void RenderFx_Update_0062(void * p1, void * p2, s32 p3, f32 p4, f32 p5, f32 p6, s32 p7, s32 p8);
void RenderFx_Update_0063(void * p1, void * p2, s32 p3, s32 p4, s32 p5, s32 p6, u32 p7, s32 p8);
void RenderFx_Stub_0064(s32 p1);
void RenderFx_Update_0065(void * p1, void * p2, s32 p3, s32 p4, s32 p5, s32 p6, s16 p7, s32 p8);
void RenderFx_Update_0066(void * p1, void * p2, s32 p3, s32 p4, s32 p5, s32 p6, s32 p7, s32 p8);
void RenderFx_Update_0067(void * p1, void * p2, s32 p3, f32 p4, f32 p5, f32 p6, s32 p7, s32 p8);
void RenderFx_Get_0068(void * p1, void * p2, s32 p3, s32 p4, s32 p5, s32 p6, s32 p7);
void RenderFx_Get_0069(void * p1, void * p2, s32 p3, s32 p4, s32 p5, s32 p6, s32 p7);
void RenderFx_Update_0070(void * p1, void * p2, s32 p3, s32 p4, s32 p5, s32 p6, s32 p7, f32 p8);
void RenderFx_Update_0071(void * p1, void * p2, s32 p3, s32 p4, s32 p5, s32 p6, s16 p7, s32 p8);

/* render/poly_pathfind_sweep_clear */
void RenderFx_Update_0072(void * p1, void * p2, s32 p3, s32 p4, s32 p5, s32 p6, s32 p7);
void RenderFx_Update_0073(void * p1, s32 p2);
void RenderFx_Update_0074(void * p1, void * p2);
s32 RenderFx_Update_0075(void * p1, s32 p2, s32 p3, s32 p4, s32 p5, s32 p6, void * p7);
s32 RenderFx_Update_0076(void * p1, s32 p2, s32 p3, s32 p4, s32 p5, s32 p6, s32 p7, void * p8);
s32 RenderFx_Update_0077(void * p1, void * p2, void * p3, void * p4, void * p5);
s32 RenderFx_Update_0078(void * p1, f32 p2, f32 p3, f32 p4, void * p5);

/* render/ray_aabb_cylinder_response */
s32 RenderFx_Calc_0079(void * p1, void * p2, void * p3);
s32 RenderFx_Calc_0080(void * p1, void * p2, void * p3);
s32 RenderFx_Dispatch_0081(void * p1, void * p2, void * p3, s32 p4, s32 p5, f32 p6, s32 p7);
s32 RenderFx_Update_0082(void * p1, void * p2, f32 p3, s32 p4, f32 p5, f32 p6, s32 p7, s32 p8, f32 p9, s32 p10);

/* render/poly_neighbor_height_valid */
void * RenderFx_Update_0083(void * p1, void * p2, s32 p3, void * p4);

/* world/grid_actor_anim_bitfields */
s32 WorldGrid_Stub_0001(void);
void WorldGrid_Update_0002(void * p1, void * p2);
void WorldGrid_Update_0003(void * p1, void * p2, void * p3);
s32 WorldGrid_Get_0004(s32 p1);
void WorldGrid_Update_0005(void * p1, void * p2, void * p3, s32 p4, s32 p5);
void WorldGrid_Calc_0006(void * p1, f32 p2, void * p3, void * p4);
void WorldGrid_Calc_0007(void * p1, f32 p2, void * p3, void * p4);
void WorldGrid_Update_0008(void * p1, s32 p2, void * p3);
void WorldGrid_Update_0009(void * p1, s32 p2, void * p3);
void WorldGrid_Update_0010(void * p1, s32 p2, void * p3);
void WorldGrid_Calc_0011(void * p1, void * p2);
void WorldGrid_Calc_0012(void * p1, void * p2, void * p3);
void WorldGrid_Update_0013(void * p1, void * p2, u32 p3);
s32 WorldGrid_Update_0014(void * p1, void * p2);

/* world/grid_sim_deferred_pass */
void WorldGrid_Update_0015(void * p1);
void WorldGrid_Update_0016(void * p1, u32 p2);
void WorldGrid_Update_0017(void * p1, void * p2);
s32 WorldGrid_Update_0018(void * p1, void * p2);
void WorldGrid_Update_0019(void * p1, void * p2);

/* world/grid_cell_streaming_cull */
void WorldGrid_Update_0020(void * p1);
void WorldGrid_Update_0021(void * p1);
void WorldGrid_Update_0022(void * p1, void * p2);
void WorldGrid_Update_0023(void * p1);
void WorldGrid_Update_0024(void * p1);

/* world/grid_active_region_dl */
void WorldGrid_Update_0025(void * p1);
void WorldGrid_Update_0026(void * p1);

/* world/grid_frustum_cell_dispatch */
void WorldGrid_Update_0027(void * p1, void * p2);

/* world/platform_sweep_riding */
void WorldEvt_Update_0001(void);
void WorldEvt_Get_0002(void * p1);
s32 WorldEvt_Calc_0003(void * p1);
void WorldEvt_Update_0004(void * p1, void * p2, void * p3);
void WorldEvt_Update_0005(void * p1, void * p2);
s32 WorldEvt_Update_0006(void * p1, void * p2);
s32 WorldEvt_Update_0007(void * p1, void * p2);
s32 WorldEvt_Update_0008(void * p1, void * p2);
f32 WorldEvt_Update_0009(void * p1, f32 p2, f32 p3);
void WorldEvt_Update_0010(void * p1, void * p2);
s32 WorldEvt_Update_0011(void * p1, void * p2, void * p3, s32 p4);
s32 WorldEvt_Update_0012(void * p1, void * p2, void * p3);
void WorldEvt_Update_0013(void * p1, void * p2);

/* world/actor_hazard_vision_nav */
void WorldEvt_Update_0014(void * p1, void * p2);
void WorldEvt_Update_0015(void * p1, void * p2);
void * WorldEvt_Update_0016(void * p1, void * p2, u8 p3);
s32 WorldEvt_Update_0017(void * p1, void * p2, s32 p3, f32 p4, f32 p5);
s32 WorldEvt_Update_0018(void * p1, void * p2, void * p3);
s32 WorldEvt_Dispatch_0019(void * p1, void * p2, void * p3);

/* world/target_los_fov_acquisition */
s32 WorldEvt_Update_0020(s32 p1, s32 p2, s32 p3, s32 p4);
s32 WorldEvt_Dispatch_0021(void * p1, void * p2, s32 p3, s32 p4);
s32 WorldEvt_Dispatch_0022(void * p1, void * p2, s32 p3, void * p4);

/* world/obstacle_avoidance_dodge */
f32 WorldEvt_Update_0023(void * p1, f32 p2, s32 p3, f32 p4, s32 p5, f32 p6);
s32 WorldEvt_Update_0024(void * p1, void * p2, void * p3, f32 p4);
s32 WorldEvt_Update_0025(void * p1);
void WorldEvt_Get_0026(void * p1, s32 p2, s32 p3, s32 p4, s32 p5, s32 p6);
void WorldEvt_Calc_0027(void * p1, void * p2, s32 p3, s32 p4, void * p5);
void WorldEvt_Update_0028(void * p1, void * p2);
void WorldEvt_Update_0029(void * p1, void * p2, void * p3);
s16 WorldEvt_Update_0030(void * p1, void * p2, void * p3, s32 p4);
void WorldEvt_Update_0031(void * p1, void * p2, f32 p3, f32 p4);
void WorldEvt_Update_0032(s32 p1, void * p2, f32 p3);
s32 WorldEvt_Update_0033(void * p1, void * p2);
s32 WorldEvt_Update_0034(void * p1, void * p2);
void WorldEvt_Stub_0035(void * p1, s32 p2, s32 p3);
void WorldEvt_Update_0036(void * p1, void * p2, void * p3, s32 p4, s32 p5);

/* world/world_event_timers_decals */
void WorldEvt_Update_0037(void * p1, void * p2, void * p3, s32 p4, s32 p5, f32 p6);
void WorldEvt_Update_0038(s32 p1, void * p2);
f32 WorldEvt_Update_0039(void * p1, f32 p2, f32 p3, f32 p4);
void WorldEvt_Update_0040(void * p1, f32 p2);
void WorldEvt_Update_0041(void * p1, void * p2, s32 p3, s32 p4);
void WorldEvt_Stub_0042(void * p1, s32 p2);
s16 WorldEvt_Get_0043(void * p1);
void WorldEvt_Get_0044(void * p1, void * p2, void * p3);
f32 WorldEvt_Update_0045(void * p1, f32 p2, f32 p3, f32 p4);
f32 WorldEvt_Calc_0046(void * p1, f32 p2, s32 p3, f32 p4);
void WorldEvt_Update_0047(void * p1, s32 p2, s32 p3, s32 p4, s32 p5, s32 p6);
void WorldEvt_Stub_0048(s32 p1, s32 p2);
void WorldEvt_Update_0049(void * p1, void * p2, s32 p3);
void WorldEvt_Update_0050(void * p1, void * p2);
void WorldEvt_Update_0051(s32 p1, s32 p2, s32 p3, s32 p4, s32 p5, s32 p6);
void WorldEvt_Get_0052(void * p1, void * p2, void * p3);

/* world/world_event_input_visor */
void WorldEvt_Update_0053(void * p1, s32 p2, u32 p3, const void * p4);
void WorldEvt_Calc_0054(void * p1, void * p2);
void WorldEvt_Step_0055(void * p1, s32 p2);
s32 WorldEvt_Get_0056(s32 p1);
void WorldEvt_Update_0057(void * p1, void * p2);

/* world/pfs_init_block_file_io */
s32 LevelLoad_Update_0001(void * p1, void * p2);
s32 LevelLoad_Update_0002(s32 p1, s32 p2);
void LevelLoad_Get_0003(s32 p1);
void LevelLoad_Get_0004(s32 p1, void * p2);
s32 LevelLoad_Update_0005(s32 p1, void * p2, s32 p3);
s32 LevelLoad_Update_0006(void * p1);
s32 LevelLoad_Update_0007(void * p1, void * p2);
s32 LevelLoad_Update_0008(void * p1, s32 p2, void * p3);
s32 LevelLoad_Update_0009(s32 p1, void * p2);
void LevelLoad_Get_0010(s8 p1);
s32 LevelLoad_Get_0011(void * p1, void * p2);
s32 LevelLoad_Update_0012(void * p1, s32 p2, s32 p3, s32 p4, s32 p5, s32 p6);
s32 LevelLoad_Update_0013(void * p1);

/* world/pfs_inode_cart_lighting */
s32 LevelLoad_Update_0014(void * p1, s32 p2, s32 p3, s32 p4, s32 p5, void * p6);
s32 LevelLoad_Update_0015(void * p1, void * p2, void * p3);
s32 LevelLoad_Update_0016(void * p1, void * p2);
s32 LevelLoad_Update_0017(void * p1);
s32 LevelLoad_Update_0018(void * p1, void * p2, s32 p3, s32 p4);
s32 LevelLoad_Get_0019(void * p1, s32 p2);
s32 LevelLoad_Get_0020(void * p1, void * p2, void * p3);
s32 LevelLoad_Update_0021(void * p1);
s32 LevelLoad_Update_0022(void * p1);
void LevelLoad_Update_0023(void * p1, s32 p2, s32 p3);
void LevelLoad_Update_0024(void * p1, s32 p2);
void LevelLoad_Update_0025(void * p1);

/* world/level_chunk_fixup_loader */
void LevelLoad_Update_0026(void * p1, s32 p2, s32 p3);
void LevelLoad_Update_0027(void * p1, void * p2);
void LevelLoad_Update_0028(void * p1, void * p2);
void LevelLoad_Update_0029(void * p1, void * p2);

/* world/grid_preload_warp_cleanup */
void LevelLoad_Update_0030(void * p1);
s32 LevelLoad_Update_0031(void * p1, s32 p2, s32 p3, void * p4, s32 p5);
void LevelLoad_Update_0032(void * p1);
void LevelLoad_Update_0033(void * p1);
void LevelLoad_Update_0034(void * p1);
void LevelLoad_Update_0035(void * p1, s32 p2);
void LevelLoad_Get_0036(void * p1);
s32 LevelLoad_Update_0037(s32 p1, s32 p2, s32 p3, void * p4);
void LevelLoad_Get_0038(void * p1, s32 p2, s32 p3);
void LevelLoad_Update_0039(void * p1);
void LevelLoad_Update_0040(void * p1);
void LevelLoad_Update_0041(void * p1);
void LevelLoad_Update_0042(void * p1);
void LevelLoad_Update_0043(void * p1);
void LevelLoad_Update_0044(s32 p1, void * p2);
s32 LevelLoad_Dispatch_0045(s32 p1);

/* world/path_fixup_player_setup */
void LevelLoad_Update_0046(void * p1, void * p2);
s32 LevelLoad_Update_0047(s32 p1, s32 p2, s32 p3);
void LevelLoad_Update_0048(void * p1);
void LevelLoad_Update_0049(s32 p1);
s32 LevelLoad_Update_0050(void * p1);
void LevelLoad_Update_0051(void * p1);
void LevelLoad_Update_0052(void * p1, s32 p2);
s32 LevelLoad_Update_0053(void * p1);
void LevelLoad_Calc_0054(s32 p1, s32 p2, s32 p3);
void LevelLoad_Update_0055(void * p1, s32 p2, s32 p3);
void LevelLoad_Update_0056(void * p1, s32 p2, s32 p3);
void LevelLoad_Update_0057(void * p1);
void LevelLoad_Update_0058(void * p1, s32 p2);

/* world/player_pool_respawn_glyph */
void LevelLoad_Update_0059(void * p1, s32 p2, s32 p3);
void LevelLoad_Update_0060(void * p1);
void LevelLoad_Update_0061(void * p1);
void LevelLoad_Update_0062(void * p1, s32 p2, s32 p3);
void LevelLoad_Update_0063(void * p1);
void LevelLoad_Update_0064(void * p1);
void LevelLoad_Update_0065(void * p1);
void LevelLoad_Update_0066(void * p1);
void LevelLoad_Update_0067(void * p1);
void LevelLoad_Update_0068(void * p1);
void LevelLoad_Stub_0069(void);
void LevelLoad_Update_0070(void * p1);

/* world/static_obj_vertex_lighting */
void WorldObj_Update_0001(void * p1, s32 p2, void * p3);
void WorldObj_Update_0002(void * p1, s32 p2);
s32 WorldObj_Update_0003(s32 p1, s32 p2, void * p3, s32 p4, s32 p5);
f32 WorldObj_Get_0004(void * p1);
s32 WorldObj_Update_0005(void * p1);
void WorldObj_Update_0006(void * p1, s32 p2, void * p3);
s32 WorldObj_Update_0007(void * p1, s32 p2, void * p3, void * p4);
s32 WorldObj_Update_0008(void);
void WorldObj_Update_0009(void * p1, void * p2, s32 p3, s32 p4, f32 p5);
void WorldObj_Update_0010(void * p1, void * p2, s32 p3, s32 p4);

/* world/static_geom_lit_cache */
void WorldObj_Update_0011(void * p1);
void WorldObj_Update_0012(void * p1, s32 p2);
void WorldObj_Update_0013(void * p1, void * p2);
void * WorldObj_Update_0014(void * p1);
void * WorldObj_Update_0015(void * p1);
void WorldObj_Update_0016(void * p1);
s32 WorldObj_Get_0017(void);
s32 WorldObj_Update_0018(void * p1, void * p2);
void WorldObj_Update_0019(void * p1, void * p2, s32 p3, s32 p4);
void WorldObj_Update_0020(void * p1);
void WorldObj_Update_0021(void * p1);
void * WorldObj_Update_0022(void * p1, void * p2);
void WorldObj_Calc_0023(void * p1);
void WorldObj_Update_0024(void * p1);
void * WorldObj_Update_0025(void * p1);
s32 WorldObj_Update_0026(s32 p1);

/* world/static_anim_track_decode */
void WorldObj_Update_0027(void * p1, s32 p2, f32 p3, void * p4);
void WorldObj_Update_0028(void * p1, s32 p2, f32 p3, void * p4);
void WorldObj_Update_0029(void * p1, void * p2, s32 p3);
s32 WorldObj_Update_0030(void * p1, void * p2, s32 p3, s32 p4, s32 p5, s32 p6);

/* world/static_cubic_spline_io */
void WorldObj_Update_0031(void * p1);
void WorldObj_Update_0032(void * p1);
void WorldObj_Update_0033(void * p1, void * p2);
f32 WorldObj_Update_0034(void * p1, f32 p2);
void WorldObj_Calc_0035(void * p1, s32 p2, f32 p3, f32 p4, f32 p5);
void * WorldObj_Get_0036(void * p1);
void WorldObj_Update_0037(void * p1, s32 p2, void * p3);
void WorldObj_Update_0038(void * p1, s32 p2, void * p3);
f32 WorldObj_Get_0039(f32 p1, s32 p2);
f32 WorldObj_Calc_0040(f32 p1, f32 p2, f32 p3);
s32 WorldObj_Get_0041(s32 p1);
u32 WorldObj_Get_0042(s32 p1, u32 p2);
u32 WorldObj_Get_0043(void * p1, u32 p2);

/* world/static_quantized_bit_width */
s32 WorldObj_Calc_0044(s32 p1);
f32 WorldObj_Calc_0045(void * p1, u32 p2, f32 p3, f32 p4);
f32 WorldObj_Calc_0046(void * p1, s32 p2);

#endif /* GAME_API_H */
