# F-08 复现环境与脚本说明

以下脚本均在实验虚拟机 Kali（192.168.129.133，用户/口令 kali/kali）上使用过。脚本内路径固定为 `/home/kali/fw/...`，通过 `echo kali | sudo -S` 获取 root；换环境复现时请按实际路径与口令调整。

## 部署位置（实验 VM）

```
/home/kali/fw/
├─ rootfs/                 # 从固件解出的 rootfs（chroot 根）
│  ├─ bin/dms              # 原版 /bin/dms
│  ├─ bin/dms.orig         # 原版备份（与 binaries/dms 一致）
│  ├─ usr/bin/qemu-arm-static
│  └─ conf/radioExtra.cap  # ate_server_port=["1060","1062"]
├─ binaries/dms            # 原版 dms 参考副本（MD5 c7b9c5baa31ea870455dc67383efff7f）
├─ restart_clean.sh        # 启动/重启 dms（chroot + qemu-arm-static）
├─ poc_F08.py              # F-08 PoC
└─ ...（本目录其余脚本）
```

`restart_clean.sh` 会创建虚拟接口 veth0–veth7、br-lan（192.168.1.1/24）、pppoe-internet，清空并重建 `rootfs/tmp/{etc,run,log,lock}`，然后：

```bash
cd /home/kali/fw/rootfs && chroot . /usr/bin/qemu-arm-static /bin/dms
```

并在 TCP 80 监听出现后返回（最多 10 秒）。

## 脚本清单

| 文件 | 用途 | 关键依赖 |
| --- | --- | --- |
| `demo_F08.sh` | 录屏用一键演示：读型号/端口 → 重启 → `ss`/`ps` → 等 25 秒 → 1060/1062 正测（`busybox id`）→ 1061 负测 | `/home/kali/fw/{poc_F08.py,restart_clean.sh,rootfs}` |
| `restart_clean.sh` | 清理并启动 dms 仿真进程（`qemu-arm-static` chroot） | Kali、sudo 口令 `kali`、rootfs |
| `restart_ate.sh` | 同上但加 `-strace`（日志 `/tmp/dms_out5.log`） | 同上 |
| `verify_ate3.sh` | 12/12 回归：3 轮全新重启 × {127.0.0.1, 192.168.1.1} × {1060, 1062} | `p_ate3.py`、`restart_clean.sh` |
| `p_ate3.py` | 向 1060/1062 发送 `echo read; touch /tmp/ate_v3_<rnd>_<port>` | 由 `verify_ate3.sh` 调用 |
| `control_f08c.sh` | 负向对照：C1 未监听 1061；C2 将 `FUN_004ad2fc` 入口写 `bx lr`（文件偏移 `0x49d2fc`）→ 1060/1062 无标记；恢复备份后正向复测 | 备份路径 `/home/kali/fw/dms.before_atectl3` |
| `timing_ate.py` | 测量 ATE 线程就绪延迟（重启后立即发包，最多轮询 15 秒） | `restart_clean.sh` |
| `chk_patch_state.sh` | 校验 `binaries/dms`、`rootfs/bin/dms`、`rootfs/bin/dms.orig` 的 MD5 与 `0x49d2fc`、`0x3b2508` 处字节 | VM 内各 dms 副本 |
| `chk_exec_env.sh` | 确认 dms 进程命令行/exe、无 gdb/strace 附加、无 LD_PRELOAD、qemu/ dms MD5 | 正在运行的 dms |
| `test_pristine_demo.sh` | 用 `dms.orig` 还原 `rootfs/bin/dms` 后跑 `demo_F08.sh`（无补丁复现复核） | `rootfs/bin/dms.orig`、`demo_F08.sh` |

## 使用建议（按顺序）

1. 确认原版二进制：
   ```bash
   md5sum /home/kali/fw/rootfs/bin/dms   # 期望 c7b9c5baa31ea870455dc67383efff7f
   ```
2. 启动/重启 dms：`bash /home/kali/fw/restart_clean.sh`
3. 确认监听与进程：
   ```bash
   ss -lun | grep -E ':1060|:1062'
   ps -eo user,pid,cmd | grep '[q]emu-arm-static /bin/dms'
   ```
4. `sleep 25`（仿真环境 ATE 线程约 20 秒才处理命令）。
5. 正向 PoC：
   ```bash
   python3 /home/kali/fw/poc_F08.py --target 127.0.0.1:1060 \
     --payload 'echo read; /bin/busybox id > /tmp/f08_uid_1060' \
     --marker-file /home/kali/fw/rootfs/tmp/f08_uid_1060 --wait 30
   ```
6. 12/12 回归：`bash /home/kali/fw/verify_ate3.sh`（每轮后查看 `rootfs/tmp/ate_v3_*`）。
7. 负向对照（可选）：`bash /home/kali/fw/control_f08c.sh`（会临时改 dms 并自动恢复，约 2 分钟）。
8. 无补丁复核（可选）：`bash /home/kali/fw/test_pristine_demo.sh`。

## 说明与注意

- `verify_ate3.sh` 在发送后立即 `ls` 展示标记；实际标记生成有延迟，以 `rootfs/tmp/ate_v3_*` 最终出现为准（证据记录为 12/12）。
- `timing_ate.py` 只等 15 秒，仿真环境可能打印 `NO marker within 15s`（ATE 延迟约 20 秒），不代表漏洞失败。
- `control_f08c.sh` 使用 `dms.before_atectl3` 备份；若不存在先手动备份 `rootfs/bin/dms`。
- 脚本中的进程匹配模式 `[q]emu-arm-static.*bin/dms` 可同时匹配带 `-strace` 的实例；避免多个 dms 同时监听 1060/1062。
- 脚本来源于实际验证过程，`demo_F08.sh`/`verify_ate3.sh` 等引用的文件需先放入 `/home/kali/fw/`（从本目录复制过去）。
- 仅在授权测试环境使用；`poc_F08.py` 默认 `--safe`。
