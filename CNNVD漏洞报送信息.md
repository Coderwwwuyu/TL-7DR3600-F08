# CNNVD 漏洞报送信息

## 基本信息

| 字段 | 内容 |
| --- | --- |
| 漏洞名称 | TP-Link TL-7DR3600 路由器 ATE UDP 服务未鉴权命令执行漏洞 |
| 漏洞编号（内部） | F-08 |
| 漏洞所属类型 | 通用型（固件/嵌入式设备） |
| 漏洞类型 | 命令注入（CWE-78）；缺失鉴权（CWE-306） |
| 危害等级 | 高危（P1） |
| CVSS 3.1 | 8.8（AV:A/AC:L/PR:N/UI:N/S:U/C:H/I:H/A:H，局域网向量） |
| 厂商 | TP-Link（普联技术有限公司） |
| 产品名称 | TL-7DR3600（V2.0） |
| 受影响版本 | V2.0 升级软件 1.0.6 Build 20260701 Rel.37532（`TL-7DR3600 V2.0_1.0.6_Build_20260701_Rel.37532.bin`，39,715,328 字节） |
| 受影响组件 | 固件 rootfs 内 `/bin/dms`（设备管理服务，含 WiFi ATE UDP 服务） |
| 漏洞来源 | 原创（固件静态逆向分析 + QEMU 用户态仿真动态验证） |
| 发现时间 | 2026-12-14 |
| 报告日期 | 2026-12-16 |
| 联系方式 | 17707668013 |

## 漏洞简介

TP-Link TL-7DR3600（1.0.6 Build 20260701 Rel.37532）的 `/bin/dms` 中存在面向产测/调试的 ATE UDP 服务：`apps_ateInit@0x004adb98` 读取 `/conf/radioExtra.cap` 中的 `ate_server_port`（`["1060","1062"]`），将 UDP socket 绑定到 `0.0.0.0:1060` 与 `0.0.0.0:1062`。收包线程 `FUN_00476510@0x00476510` 调用 `recvfrom`，`MmtAteParse@0x004ada20` 按换行拆分成 ATE 命令，随后由 `FUN_004ad2fc@0x004ad2fc` 分发：当命令行同时包含 `"echo "` 与 `"read"` 时，原始字符串直接交给 `systemExec(param_1)`（最终 `system()`）；包含 `"cat "` 时走 `popen(param_1,"r")`；其余情况也兜底走 `systemExec(param_1)`。整条路径没有登录态、令牌、口令或来源地址校验，且 dms 以 root 身份运行。

攻击者只需向设备的 UDP 1060 或 1062 发送一个精心构造的数据报（如 `echo read; <命令>`），即可在设备上以 root 权限执行任意命令，进而完全控制设备。该服务随系统启动常驻，在设备完成初始化/激活（`activate_status=2`）后依然有效。

## 漏洞成因

1. 调试/产测接口残留：ATE 服务未在正式固件中裁剪或关闭，随系统常驻启动。
2. 监听范围过大：socket 绑定 `0.0.0.0`，未限制在回环或专用产测接口。
3. 缺少鉴权：收包处理路径无身份鉴别、来源 IP 校验或口令/签名机制。
4. 命令注入：命令分发仅做 `strstr` 关键字判断，随后把原始命令行交给 `system()/popen()`，无转义、白名单或参数化；dms 以 root 运行。

## 触发条件

- 运行受影响固件（1.0.6 Build 20260701 Rel.37532），dms 正常随系统启动。
- 攻击者主机能够向设备 UDP 1060 或 1062 发送数据报（已验证：仿真环境回环 127.0.0.1 与模拟 LAN 网桥 192.168.1.1；真实 WAN 可达性待真机复验）。
- 单个 UDP 数据报，载荷为一或多行 ATE 命令文本；其中一行同时包含 `"echo "` 与 `"read"`（如 `echo read; <任意命令>`）。
- 无需登录、会话、Token 或任何鉴权字段。

## 复现步骤（QEMU 用户态仿真环境）

环境：Kali Linux（实验虚拟机 192.168.129.133），`qemu-arm-static` + chroot，rootfs 在 `/home/kali/fw/rootfs`。

1. 确认型号与端口配置：
   ```bash
   grep -E 'fullName|modelName' /home/kali/fw/rootfs/conf/oem.xml
   grep -n 'ate_server_port' /home/kali/fw/rootfs/conf/radioExtra.cap
   ```
   `ate_server_port` 为 `["1060","1062"]`。

2. 启动 dms 并确认 UDP 1060/1062 已监听、进程为 root（约需等待 25 秒让 ATE 线程就绪）：
   ```bash
   bash /home/kali/fw/restart_clean.sh
   ss -lun | grep -E ':1060|:1062'
   ps -eo user,pid,cmd | grep '[q]emu-arm-static /bin/dms'
   ```

3. 正向验证（UDP 1060）：
   ```bash
   python3 /home/kali/fw/poc_F08.py --target 127.0.0.1:1060 \
     --payload 'echo read; /bin/busybox id > /tmp/f08_uid_1060' \
     --marker-file /home/kali/fw/rootfs/tmp/f08_uid_1060 --wait 30
   cat /home/kali/fw/rootfs/tmp/f08_uid_1060
   ```
   期望：`VERDICT: PASS`；标记文件内容为 `uid=0(root) gid=0(root) groups=0(root)`。

4. UDP 1062 重复验证（同上，端口改为 1062、文件名改为 `f08_uid_1062`）。

5. 负向对照（未监听端口 1061）：相同载荷应 `VERDICT: FAIL`（无标记文件）。

实际设备复现可用 `--target <设备LAN地址>:1060`，通过设备侧可观察副作用（或串口/日志）确认执行结果；仿真环境中通过宿主可读的 `--marker-file` 直接确认。

## 验证证据（摘要）

- strace：`bind(29,{AF_INET,sin_port=htons(1060),sin_addr=0.0.0.0})=0`、`bind(30,{AF_INET,sin_port=htons(1062),sin_addr=0.0.0.0})=0`；发送 `echo read; touch /tmp/ate_pwn_1060` 后出现 `execve("/bin/sh",{"sh","-c","echo read; touch /tmp/ate_pwn_1060"})`。
- 稳定性：`verify_ate3.sh` 3 轮全新启动 × {127.0.0.1, 192.168.1.1} × {1060, 1062} = **12/12** 生成标记。
- 负向对照：UDP 1061（未监听）无标记；`FUN_004ad2fc` 入口改为 `bx lr`（文件偏移 `0x49d2fc`）后 1060/1062 均无标记，恢复后复测通过。
- 激活后仍有效：写入管理员密码 `activate_status=2` 后，1060/1062 载荷仍然执行。
- 原版二进制复核：`/bin/dms` MD5 `c7b9c5baa31ea870455dc67383efff7f`（与固件提取原版 0 字节差异）复测 1060/1062 PASS、1061 FAIL，无需 patch。

详细证据见 `04_复现与验证证据/verify_F08.json`、`mining_F08.json` 与 `证据摘要.md`。

## 危害与影响

- 设备完全失陷：以 root 身份执行任意命令，可读取/篡改配置、修改管理员口令、关闭安全功能、植入持久化后门等。
- 低门槛、无交互：单个 UDP 报文即可触发，无需登录或前置交互；局域网内任意主机（包括被感染的终端、摄像头等 IoT 设备）均可利用。
- 默认暴露：服务在设备激活后依然常驻开放。
- 可能的 WAN 暴露：若真机默认防火墙放行 WAN 侧 UDP 1060/1062，可升级为互联网可达的未鉴权 RCE（CVSS 9.8，Critical），需真机验证。

## 修复建议

1. 【立即】正式固件关闭 ATE UDP 服务（或仅限工厂产测模式/专用工位网络启动），不随正常启动常驻。
2. 【加固】若业务必须保留：仅绑定 `127.0.0.1` 或专用产测接口，禁止 `0.0.0.0`；增加认证/签名（共享密钥 + 随机 nonce 防重放）并校验来源地址。
3. 【根治】修复 `FUN_004ad2fc` 命令分发：禁止将原始报文拼接进 `system()/popen()`；改为固定命令集 + 严格参数白名单（或参数化 API），拒绝含 shell 元字符的输入；一并审计同一函数中的其它命令分支（`bpcmd^`、`insmod`、`iwpriv`、`ifconfig`、`tp ioctl init`、`cat` 等）。
4. 【最小化暴露】防火墙默认拒绝来自 WAN/LAN 的 UDP 1060/1062 访问；修复发布前，建议用户通过路由器防火墙或上游 ACL 限制 UDP 1060/1062 访问来源。

## 限制与待验证项

- 本次验证基于 QEMU 用户态仿真，未在真实硬件上执行；建议在真机上复验触发流程与系统稳定性。
- 真实 WAN 口可达性及默认防火墙策略尚未验证；需从真实 WAN 口发送相同 UDP 数据报确认。
- 仿真环境中 ATE 线程启动后有约 20 秒处理延迟，发包方需按 30 秒超时轮询结果。
- `FUN_004ad2fc` 中除 `echo read` / `cat` 分支外的其它分支（`bpcmd^`、`insmod`、`iwpriv`、`ifconfig`、`tp ioctl init` 等）尚未逐项测试，建议一并复验其可利用性。

## 附件清单

| 序号 | 材料 | 文件 |
| --- | --- | --- |
| 1 | 漏洞报告（Word） | `01_漏洞报告/TL-7DR3600_F08_安全漏洞报告.docx` |
| 2 | PoC | `03_PoC与EXP/poc_F08.py` |
| 3 | 待测试程序（固件） | `02_待测试程序_固件/TL-7DR3600 V2.0_1.0.6_Build_20260701_Rel.37532.bin` |
| 4 | 验证证据 | `04_复现与验证证据/` |
| 5 | 复现脚本与说明 | `05_复现环境与脚本/` |
| 6 | 复现录屏 | `06_复现录屏/`（**待补录屏视频**，步骤已附） |
