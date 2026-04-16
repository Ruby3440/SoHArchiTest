#include "soh/Enhancements/game-interactor/GameInteractor_Hooks.h"
#include "soh/ShipInit.hpp"
#include "soh/Enhancements/randomizer/SeedContext.h"

extern "C" {
#include "functions.h"
extern PlayState* gPlayState;
#include "src/overlays/actors/ovl_Door_Shutter/z_door_shutter.h"
extern s32 DoorShutter_SetupDoor(DoorShutter* doorShutter, PlayState* play);
}

void RegisterShuffleDoors() {
    bool shouldRegister = IS_RANDO && RAND_GET_OPTION(RSK_SHUFFLE_DUNGEON_DOORS);

    // Skip room transition (transiActorCtx lookup + room swap) and load destination room.
    COND_VB_SHOULD(VB_DOOR_SHUTTER_HANDLE_ROOM_TRANSITION, shouldRegister, {
        DoorShutter* doorShutter = va_arg(args, DoorShutter*);

        doorShutter->dyna.actor.room = gPlayState->roomCtx.curRoom.num;
        *should = false;
    });

    // Skip the 30-frame walk-through cutscene delay and immediately release the player,
    // since shuffled doors don't lead to the expected room transition.
    COND_VB_SHOULD(VB_DOOR_SHUTTER_WALK_THROUGH_CS, shouldRegister, {
        DoorShutter* doorShutter = va_arg(args, DoorShutter*);

        Player_SetCsActionWithHaltedActors(gPlayState, NULL, 7);
        DoorShutter_SetupDoor(doorShutter, gPlayState);
        *should = false;
    });
}

static RegisterShipInitFunc initFunc(RegisterShuffleDoors, { "IS_RANDO" });
