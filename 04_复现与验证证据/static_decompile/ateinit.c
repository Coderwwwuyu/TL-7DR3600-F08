//========================================================
// FUNC apps_ateInit @ 004adb98 size=540
//========================================================

undefined4 apps_ateInit(int param_1)

{
  code *pcVar1;
  void *pvVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  undefined4 uVar6;
  undefined2 *puVar7;
  int iVar8;
  undefined4 local_74;
  sockaddr local_70;
  undefined1 auStack_60 [52];
  int local_2c;
  
  iVar3 = DAT_004addb4;
  ateServerPortInit();
  taskSharedMutexInit(*(int *)(iVar3 + 0x4adbb8 + DAT_004addb8) + 0x810);
  pvVar2 = memset(auStack_60,0,0x38);
  iVar5 = DAT_004addbc + 0x4adbe8;
  *(undefined4 *)(param_1 + 0x830) = 0;
  iVar3 = modelRead(iVar5,pvVar2,0x38);
  if (iVar3 < 0) {
LAB_004add04:
    uVar6 = 0xffffffff;
  }
  else {
    uVar6 = 0;
    if (local_2c != 0) {
      iVar3 = registerVerNotify(iVar5,0,DAT_004addc0 + 0x4adc1c);
      if (iVar3 != 0) {
        printf((char *)(DAT_004addcc + 0x4adc44),DAT_004addc8 + 0x4adc40,DAT_004addc4 + 0x4adc3c,
               DAT_004addd0);
        uRam00000000 = 0;
                    /* WARNING: Does not return */
        pcVar1 = (code *)software_udf(0,0x4adc48);
        (*pcVar1)();
      }
      iVar8 = param_1 + 0x810;
      taskSharedMutexLock(iVar8);
      iVar5 = DAT_004addd8;
      pvVar2 = (void *)(param_1 + 6);
      puVar7 = (undefined2 *)(DAT_004addd4 + 0x4adc6c);
      for (iVar3 = 0; iVar4 = getRadioNum(), iVar3 < iVar4; iVar3 = iVar3 + 1) {
        *(undefined2 *)((int)pvVar2 + -2) = *puVar7;
        local_74 = 1;
        iVar4 = socket(2,iVar5,0x11);
        *(int *)((int)pvVar2 + -6) = iVar4;
        if (iVar4 < 0) {
LAB_004adcfc:
          taskSharedMutexUnlock(iVar8);
          goto LAB_004add04;
        }
        iVar4 = setsockopt(iVar4,1,0xf,&local_74,4);
        if (iVar4 < 0) {
LAB_004adce4:
          close(*(int *)(param_1 + iVar3 * 0x408));
          *(undefined4 *)(param_1 + iVar3 * 0x408) = 0xffffffff;
          goto LAB_004adcfc;
        }
        iVar4 = setsockopt(*(int *)((int)pvVar2 + -6),1,2,&local_74,4);
        if (iVar4 < 0) goto LAB_004adce4;
        memset(&local_70,0,0x10);
        local_70.sa_family = 2;
        local_70.sa_data._0_2_ = htons(*(uint16_t *)((int)pvVar2 + -2));
        local_70.sa_data._2_4_ = htonl(0);
        iVar4 = bind(*(int *)((int)pvVar2 + -6),&local_70,0x10);
        if ((iVar4 < 0) ||
           (iVar4 = wlanBusinessAddSock(*(undefined4 *)((int)pvVar2 + -6)), iVar4 != 0))
        goto LAB_004adce4;
        registerInternalPort(*puVar7);
        memset(pvVar2,0,0x400);
        pvVar2 = (void *)((int)pvVar2 + 0x408);
        puVar7 = puVar7 + 1;
      }
      taskSharedMutexUnlock(iVar8);
      uVar6 = 0;
    }
  }
  return uVar6;
}


//========================================================
// FUNC apps_ateDeInit @ 004adb1c size=124
//========================================================

undefined4 apps_ateDeInit(int param_1)

{
  int iVar1;
  undefined2 *puVar2;
  int iVar3;
  
  if (param_1 != 0) {
    taskSharedMutexLock(param_1 + 0x810);
    puVar2 = (undefined2 *)(param_1 + 4);
    for (iVar3 = 0; iVar1 = getRadioNum(), iVar3 < iVar1; iVar3 = iVar3 + 1) {
      if (0 < *(int *)(puVar2 + -2)) {
        wlanBusinessRemoveSock();
        close(*(int *)(puVar2 + -2));
        *(undefined4 *)(puVar2 + -2) = 0xffffffff;
        unRegisterInternalPort(*puVar2);
      }
      puVar2 = puVar2 + 0x204;
    }
    taskSharedMutexUnlock(param_1 + 0x810);
    return 0;
  }
  return 0xffffffff;
}


//========================================================
// FUNC ateServerPortInit @ 004ad90c size=48
//========================================================

void ateServerPortInit(void)

{
  undefined2 uVar1;
  int iVar2;
  uint uVar3;
  undefined2 *puVar4;
  
  puVar4 = (undefined2 *)(DAT_004ad93c + 0x4ad920);
  for (uVar3 = 0; iVar2 = getRadioNum(), (int)uVar3 < iVar2; uVar3 = uVar3 + 1) {
    uVar1 = getAteServerPort(uVar3 & 0xff);
    *puVar4 = uVar1;
    puVar4 = puVar4 + 1;
  }
  return;
}


//========================================================
// FUNC cmdTableInit @ 004ad940 size=132
//========================================================

void cmdTableInit(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  int iVar5;
  int iVar6;
  
  iVar3 = 0;
  iVar6 = DAT_004ad9c4 + 0x4ad958;
  iVar5 = *(int *)(iVar6 + DAT_004ad9c8);
  piVar4 = (int *)(DAT_004ad9cc + 0x4ad964);
  while( true ) {
    iVar1 = getRadioNum();
    iVar2 = DAT_004ad9d4;
    if (iVar1 <= iVar3) break;
    *piVar4 = iVar3;
    iVar2 = *(int *)(iVar6 + iVar2);
    iVar3 = iVar3 + 1;
    piVar4[2] = iVar5;
    piVar4[1] = iVar2;
    iVar5 = iVar5 + 0x400;
    piVar4 = piVar4 + 3;
  }
  iVar5 = getRadioNum();
  if (iVar5 != iVar3) {
    return;
  }
  iVar5 = DAT_004ad9d0 + 0x4ad994 + iVar3 * 0xc;
  *(undefined4 *)(DAT_004ad9d0 + 0x4ad994 + iVar3 * 0xc) = 0xffffffff;
  *(undefined4 *)(iVar5 + 4) = 0;
  *(undefined4 *)(iVar5 + 8) = 0;
  return;
}


