/* Actor effect pool teardown, channel stepping/evaluation, and level-ID mapping helpers. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "actor/effect_pool_teardown.h"

#define ACTOR_FX_MODE_RAMP       0
#define ACTOR_FX_MODE_FLICKER    1
#define ACTOR_FX_INV_255         0.00392156862745098
#define ACTOR_FX_SAMPLE_COUNT_F  16.0f
#define ACTOR_FX_AREA_SUB_RANGE  100U

void ActorFx_Update_0104(void *pool_raw) {
    ActorFxPool *pool = pool_raw;
    u32 int_mask = __osDisableInt();
    ActorFxNode *node = (ActorFxNode *)(uintptr_t)pool->active_list.head;

    while (node != NULL) {
        ActorFxNode *next_node = node->prev;

        ListHead_Remove(&pool->active_list, node);
        CoreList_Get_0002(&pool->free_list, (s32)(uintptr_t)node);
        node = next_node;
    }

    pool->active_count = 0U;
    __osRestoreInt(int_mask);
}

void ActorFx_Step_0105(void *channel_raw, s32 desc_addr) {
    ActorFxChannel *channel = channel_raw;

    channel->desc = (ActorFxChannelDesc *)(uintptr_t)desc_addr;
    channel->timer = 0.0f;
    channel->value = 0.0f;
}

s32 ActorFx_Update_0106(void *channel_raw) {
    ActorFxChannel *channel = channel_raw;
    const ActorFxChannelDesc *desc = channel->desc;
    void *timing_raw = gCoreState_0129;
    const ActorFxTimingConfig *timing = timing_raw;
    f64 dt = 1.0 / (f64)timing->frame_divisor;

    switch (desc->mode) {
        case ACTOR_FX_MODE_RAMP: {
            f32 next_timer = (f32)((f64)channel->timer + dt);

            channel->timer = next_timer;
            if (desc->duration <= next_timer) {
                return 1;
            }
            return 0;
        }

        case ACTOR_FX_MODE_FLICKER: {
            f32 next_timer = (f32)((f64)channel->timer - dt);

            channel->timer = next_timer;
            if (next_timer <= 0.0f) {
                f32 min_val = (f32)((f64)desc->data.flicker.min_level * ACTOR_FX_INV_255);
                f32 max_val = (f32)((f64)desc->data.flicker.max_level * ACTOR_FX_INV_255);

                channel->timer = next_timer + desc->data.flicker.period;
                channel->value = Math_Update_0064(min_val, max_val);
            }
            return 0;
        }

        default:
            return 0;
    }
}

f32 ActorFx_Calc_0107(void *channel_raw) {
    ActorFxChannel *channel = channel_raw;
    const ActorFxChannelDesc *desc = channel->desc;

    switch (desc->mode) {
        case ACTOR_FX_MODE_RAMP: {
            s32 sample_idx = (s32)((channel->timer * ACTOR_FX_SAMPLE_COUNT_F) / desc->duration);
            u8 sample = desc->data.samples[sample_idx];

            return (f32)((f64)sample * ACTOR_FX_INV_255);
        }

        case ACTOR_FX_MODE_FLICKER:
            return channel->value;

        default:
            return 0.0f;
    }
}

s32 ActorFx_Get_0108(s32 level_index) {
    switch (level_index) {
        case 1:
            return 1100;
        case 2:
            return 1200;
        case 3:
            return 1300;
        case 4:
            return 1400;
        case 5:
            return 2100;
        case 6:
            return 2200;
        case 7:
            return 2300;
        case 8:
            return 3100;
        case 9:
            return 3200;
        case 10:
            return 3300;
        case 11:
            return 3400;
        case 12:
            return 4100;
        case 13:
            return 4200;
        case 14:
            return 4300;
        case 15:
            return 4400;
        case 16:
            return 5100;
        case 17:
            return 5200;
        case 18:
            return 5300;
        case 19:
            return 5400;
        case 20:
            return 5500;
        default:
            return -1;
    }
}

s32 ActorFx_Dispatch_0109(s32 area_id) {
    switch (area_id / 1000) {
        case 1:
            if ((u32)(area_id - 1100) < ACTOR_FX_AREA_SUB_RANGE) {
                return 1;
            }
            if ((u32)(area_id - 1200) < ACTOR_FX_AREA_SUB_RANGE) {
                return 2;
            }
            if ((u32)(area_id - 1300) < ACTOR_FX_AREA_SUB_RANGE) {
                return 3;
            }
            if ((u32)(area_id - 1400) < ACTOR_FX_AREA_SUB_RANGE) {
                return 4;
            }
            break;

        case 2:
            if ((u32)(area_id - 2100) < ACTOR_FX_AREA_SUB_RANGE) {
                return 5;
            }
            if ((u32)(area_id - 2200) < ACTOR_FX_AREA_SUB_RANGE) {
                return 6;
            }
            if ((u32)(area_id - 2300) < ACTOR_FX_AREA_SUB_RANGE) {
                return 7;
            }
            break;

        case 3:
            if ((u32)(area_id - 3100) < ACTOR_FX_AREA_SUB_RANGE) {
                return 8;
            }
            if ((u32)(area_id - 3200) < ACTOR_FX_AREA_SUB_RANGE) {
                return 9;
            }
            if ((u32)(area_id - 3300) < ACTOR_FX_AREA_SUB_RANGE) {
                return 10;
            }
            if ((u32)(area_id - 3400) < ACTOR_FX_AREA_SUB_RANGE) {
                return 11;
            }
            break;

        case 4:
            if ((u32)(area_id - 4100) < ACTOR_FX_AREA_SUB_RANGE) {
                return 12;
            }
            if ((u32)(area_id - 4200) < ACTOR_FX_AREA_SUB_RANGE) {
                return 13;
            }
            if ((u32)(area_id - 4300) < ACTOR_FX_AREA_SUB_RANGE) {
                return 14;
            }
            if ((u32)(area_id - 4400) < ACTOR_FX_AREA_SUB_RANGE) {
                return 15;
            }
            break;

        case 5:
            if ((u32)(area_id - 5100) < ACTOR_FX_AREA_SUB_RANGE) {
                return 16;
            }
            if ((u32)(area_id - 5200) < ACTOR_FX_AREA_SUB_RANGE) {
                return 17;
            }
            if ((u32)(area_id - 5300) < ACTOR_FX_AREA_SUB_RANGE) {
                return 18;
            }
            if ((u32)(area_id - 5400) < ACTOR_FX_AREA_SUB_RANGE) {
                return 19;
            }
            if ((u32)(area_id - 5500) < ACTOR_FX_AREA_SUB_RANGE) {
                return 20;
            }
            break;

        default:
            break;
    }

    return 0;
}
