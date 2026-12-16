// ==== .GetGroundBlip__10GroundBlipFv @ 1008efe0 ====

undefined4 .debug::_GetGroundBlip__10GroundBlipFv(void)

{
  longlong lVar1;
  undefined1 local_20 [32];
  
                    /* VCALL slot 0x28: BeginRenderFrame | DrawColorTable | GetCurrentSize |
                       GetOffset | IsCamera | PossibleTarget | PrivateUpdate | UnAdvertiseService |
                       WriteDataFork */
  lVar1 = FUN_100a3200();
  if (0 < lVar1) {
    _Get__14Collection_gdcFlPl(DAT_100b8ae4,lVar1 + -1,local_20);
                    /* VCALL slot 0x20: CloseDataFork | CloseSocket | CycleAllColors |
                       DisplayStartGameMessage | GetPixelValue | GetScene | IsClump | Refresh |
                       Remove | SetControlledThing | StartSoundEffect */
    FUN_100a3200(DAT_100b8ae4,lVar1 + -1);
  }
  return 0;
}
