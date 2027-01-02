# Studio source releases

These instructions cover DOS 1.7, DOS 1.8 and Win16 2.0.1. Older releases and Git history can still contain compiled programs. Use a clean directory and keep earlier takes, custom settings and patches separate.

## Windows security hold

Defender blocked the previous WINST20.ZIP. The trigger is unresolved. No independent malware clearance has been obtained. Leave that archive blocked, keep protection enabled and defer running the Windows build until independent review. The Win16 source is published for inspection. Local compilation reproduced the previous executable byte for byte. Checksums identify files and cannot establish safety.

## Verify the downloads

Compare each archive with [SHA256SUMS.txt](downloads/SHA256SUMS.txt). For example, from the download directory in PowerShell 5.1 run

```powershell
Get-FileHash -Algorithm SHA256 -Path .\DOS18SRC.ZIP,.\WIN20SRC.ZIP | Format-List Path,Hash
```

Stop on a mismatch. Review the source and batch files before using them.

## Build records

- DOS18SRC.ZIP contains FB18. Its BUILD.BAT ran under DOSBox with DOS NASM 2.16.03. STUDIO.COM matched the host build. All 21 simulation, timing and boundary checks passed. Real hardware tests are pending.
- DOS17SRC.ZIP contains FB17. The five BIN files are compressed screen data included by NASM. TAKE01.MID is a short channel 16 test. From a fresh FB17 directory, use BUILD.BAT with NASM.EXE and its DOS extender available. The DOSBox build with NASM 2.16.03 reproduced both outputs. The host tests passed with Unicorn 2.
- WIN20SRC.ZIP contains WIN20. The Win16 target uses WCC with the large memory model and WLINK. The cross-build used Open Watcom 2.0 dated 2027-01-01. The separate DOS CHECK.C regression test passed in DOSBox. These checks do not exercise the Windows MIDI drivers.
- For either package, RELEASE.PY runs on a modern Python 3 host in a clean source directory. The DOS packager also needs NASM and Unicorn. Both use explicit file lists and fixed timestamps. ZIP compression can differ across zlib versions. Keep the generated archives out of working take folders.

Reference SHA-256 values for comparison only. Toolchain differences may affect these values.

```
5226f989982216ad4c4d9077938839734978efd47463d7f9ffdf2874af6e7242  SBTEST.COM
bda7c033a5b9c943eb9db4310ba30d6b09c13e23fbae34f054a55806b16fe527  FB17/STUDIO.COM
971a13fe78b71e279c8304449c9a4922f406665a677e4db3d64d393a40a64045  FB18/STUDIO.COM
1d918dcd81c2a1abd26fcc54f725f724e81c75c8c7388ecf2422dc8f111673df  WINSTUD.EXE
```
