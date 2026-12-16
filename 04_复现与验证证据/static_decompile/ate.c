//========================================================
// FUNC MmtAteParse @ 004ada20 size=244
//========================================================

undefined4 MmtAteParse(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  char *pcVar1;
  undefined4 uVar2;
  uint uVar3;
  uint uVar4;
  undefined4 *puVar5;
  char *__delim;
  undefined4 in_stack_000003f8;
  char *local_134;
  undefined4 auStack_130 [65];
  undefined4 uStack_c;
  undefined4 uStack_8;
  undefined4 uStack_4;
  
  uStack_c = param_2;
  uStack_8 = param_3;
  uStack_4 = param_4;
  memset(auStack_130,0,0x100);
  local_134 = (char *)0x0;
  pcVar1 = strtok_r((char *)((int)&uStack_c + 2),(char *)(DAT_004adb14 + 0x4ada64),&local_134);
  __delim = (char *)(DAT_004adb18 + 0x4ada7c);
  puVar5 = auStack_130;
  for (uVar3 = 0; (int)uVar3 < 0x40 && pcVar1 != (char *)0x0; uVar3 = uVar3 + 1) {
    *puVar5 = pcVar1;
    pcVar1 = strtok_r((char *)0x0,__delim,&local_134);
    puVar5 = puVar5 + 1;
  }
  if (uVar3 == 0x40 && pcVar1 != (char *)0x0) {
    uVar3 = 0xffffffff;
  }
  if (uVar3 - 1 < 0x40) {
    uVar4 = 0;
    uVar2 = 0;
    do {
      if (uVar3 - 1 == uVar4) {
        uVar2 = 1;
      }
      puVar5 = auStack_130 + uVar4;
      uVar4 = uVar4 + 1;
      FUN_004ad2fc(*puVar5,param_1,in_stack_000003f8,uVar2);
    } while (uVar4 != uVar3);
    uVar2 = 0;
  }
  else {
    uVar2 = 0xffffffff;
  }
  return uVar2;
}


