# The engine: Blood II against Shogo

This document gives the result of the engine survey (2026-12). It
compares each engine function of Blood II with the engine of *Shogo:
Mobile Armor Division* (`../shogosrc`). Both games use LithTech 1.0.
Blood II's engine is build 26.8 of February 1999.

The data for each function is in `progress/engine/<BINARY>.csv`.

## Summary

* `SOFT.REN` and `IMA.DLL` are the same code as Shogo's. `IMA.DLL` is the
  same file. Shogo's `soft.ren` is a relink of Blood II's.
* `SERVER.DLL`: 63% of the engine bytes are the same as Shogo's, and
  36% are changed versions of Shogo functions. Blood II adds almost no
  functions to it.
* `CLIENT.EXE`: 52% of the bytes are the same, 45% are changed, and 3%
  are class c. A later check found that the class c rows are all
  Shogo functions: `CLIENT.EXE` has no Blood II-only code (see "The
  Blood II-only code").
* `D3D.REN` is the binary with the most changes: 4% of the bytes are the
  same, 63% are changed and 33% are only in Blood II.
* `SOFTSND.DLL`: 49% is the same and 51% is changed.
* Blood II's engine is compiled with Visual C++ 5.0 SP3
  (`msvc-5.00-7303`), not with Shogo's hybrid compiler. Thus the same
  source gives different code in the two games. About 1,100 Blood II
  functions have the same source as a Shogo function, but different
  code.
* The object sizes and the member offsets of the main engine structures
  are the same in the two games. We found no structure change that is
  certain (see "Structures").

## Method

The survey scripts are not in the repository. Their copy is in
`out/scratch/engine-survey/`.

1. Disassemble the six Blood II binaries and the six Shogo binaries
   (`exedump.py`). Use the function lists in `out/reference/`.
2. Calculate a hash of each function. Mask the addresses in the image,
   the string pointers and the imports. A second ("loose") hash also
   masks all numbers.
3. Pair the functions. First use the hashes and the string sets that
   occur only one time in each binary as anchors. Keep the longest
   increasing sequence of anchors (the link order is the same). Then
   align the functions between two anchors (Needleman-Wunsch, with a
   score from the instruction pairs). A pair is a changed version if
   the instructions are at least 50% the same, or 45% with a shared
   string.
4. Pair more functions with the call graph. A function that is not
   paired gets the free Shogo function whose callers and callees are the
   partners of its own callers and callees.
5. Compile the engine sources of `../shogosrc` with `msvc-5.00-7303`
   (client `/O2 /G5`, server `/O1 /G5`), and compare each object with
   the Blood II binaries (`exematch`). An identical function has the
   same source in the two games.
6. Give each function a source file: the file of its Shogo partner. For
   this, use the file map of `../shogosrc` (`out/progress/pairs.csv`,
   the range comments of its sources and its `exematch` results). A
   function without a partner gets the file of its neighbours.

### The classes

| Class | Meaning |
|---|---|
| a1 | The same code as a Shogo function (masked hash or identical alignment). |
| a2 | The same source as a Shogo function: the `msvc-5.00-7303` object of shogosrc's source is identical to the Blood II function. The code is different from Shogo's because the compilers are different. |
| b | A changed version of a Shogo function. The `note` column gives the kind: `changed`, `longer`, `shorter`, `constants/offsets only`, or `call-graph` (paired by step 4). |
| c | Only in Blood II. |

The CSV columns are `address`, `size`, `class`, `shogo_address`,
`shogo_file`, `blood2_file`, `note`, `region` (`engine`, `lib` or
`runtime`), `shogo_status` (the status of the Shogo partner in
shogosrc: `identical`, `near` or `not identical`) and `shogo_symbol`.

### Limits

* Class b is a maximum. Many b functions are perhaps a2 functions:
  shogosrc has not written their source yet, or its source gives the
  same code with VC6 but not with VC5 (a different count or order of
  declarations). Do the test of step 5 again after the import.
* Some rows of the function lists start inside a function (a data
  pointer into the code, for example 0x444553). Step 5 removes these
  rows when an object covers them. Other such rows give false c
  functions. The CSV marks a c row that comes from a data pointer.
* The ranges in "The file map" are approximate. A function that the
  linker folds (identical COMDAT folding) can be far from its file.

## Counts

Only the engine part of each binary (not Monolith's libraries and not
the C runtime).

| Binary | Functions | a1 | a2 | b | c | Bytes | a1 bytes | a2 bytes | b bytes | c bytes |
|---|--:|--:|--:|--:|--:|--:|--:|--:|--:|--:|
| `CLIENT.EXE` | 2,198 | 1,055 | 768 | 322 | 53 | 407,423 | 61,844 | 148,942 | 183,983 (45.2%) | 12,654 (3.1%) |
| `SERVER.DLL` | 1,385 | 908 | 328 | 144 | 5 | 175,196 | 54,582 | 56,497 | 63,934 (36.5%) | 183 (0.1%) |
| `D3D.REN` | 335 | 76 | 4 | 178 | 77 | 262,234 | 5,680 | 5,684 | 164,651 (62.8%) | 86,219 (32.9%) |
| `SOFT.REN` | 287 | 287 | 0 | 0 | 0 | 160,871 | 160,871 | 0 | 0 | 0 |
| `SOFTSND.DLL` | 70 | 54 | 0 | 15 | 1 | 10,515 | 5,115 | 0 | 5,363 (51.0%) | 37 (0.4%) |
| `IMA.DLL` | 88 | 88 | 0 | 0 | 0 | 6,751 | 6,751 | 0 | 0 | 0 |

The status in shogosrc of the partners of class b:

| Binary | b: partner identical in shogosrc | b: partner not identical yet |
|---|---|---|
| `CLIENT.EXE` | 132 functions, 51,988 bytes | 190 functions, 131,995 bytes |
| `SERVER.DLL` | 81 functions, 23,195 bytes | 63 functions, 40,739 bytes |
| `D3D.REN` | 92 functions, 18,091 bytes | 86 functions, 146,560 bytes |
| `SOFTSND.DLL` | 12 functions, 2,096 bytes | 3 functions, 3,267 bytes |

The a2 functions of `CLIENT.EXE` and `SERVER.DLL` are almost all
identical in shogosrc: the import gives them with no change.

## Monolith's libraries in the engine binaries

| Binary | Range | Library |
|---|---|---|
| `CLIENT.EXE` | 0x4686c0.. | StdLith |
| `CLIENT.EXE` | 0x468fa0.. | RezMgr |
| `CLIENT.EXE` | 0x46b310.. | Lith, then `libcmt` |
| `SERVER.DLL` | 0x1002bc70.. | StdLith |
| `SERVER.DLL` | 0x1003d3b0..0x100406e0 | RezMgr and Lith, mixed with runtime functions. Shogo's `server.dll` has RezMgr at 0x1003d0c0..0x1003fc40 and Lith at 0x10040bb0. |
| `SOFTSND.DLL` | 0x1000ea10..0x10010c2b | StdLith and DSndMgr (`C:\proj\DSndMgr\DSNDMGR.CPP`). Shogo's `SoftSnd.dll` has the same run at 0x1000eac0..0x10010ce0. |
| `SOFTSND.DLL` | 0x100122d0..0x10012783 | Lith |
| `D3D.REN` | 0x10041080..0x100411ae | StdLith |

The application ranges of `build/targets.py` include these libraries.

## The file map

The source files of each binary, in Blood II's link order. The counts
are a/b/c. A file name `new? (after X)` is a run of class c functions
after the file X. A file can have more than one run; the range is the
largest run with its near neighbours. In `CLIENT.EXE` and `SERVER.DLL`
the `new?` rows are Shogo functions, not new files (see "The Blood
II-only code").

### `CLIENT.EXE`

| File | Blood II range | Functions a/b/c | Bytes a/b/c |
|---|---|---|---|
| animtracker.cpp | 0x401000..0x40145d | 9/0/0 | 1062/0/0 |
| bindmgr.cpp | 0x4014d0..0x4015f3 | 5/0/0 | 269/0/0 |
| c_net.cpp | 0x401600..0x40181d | 0/2/0 | 0/541/0 |
| c_util.cpp | 0x401970..0x402973 | 30/5/0 | 2653/1180/0 |
| classbind.cpp | 0x402980..0x402b8b | 7/1/0 | 285/184/0 |
| classmgr.cpp | 0x402b90..0x403125 | 9/0/0 | 1383/0/0 |
| client.cpp | 0x403130..0x404014 | 4/3/0 | 894/2867/0 |
| client_filemgr.cpp | 0x404020..0x4049fd | 19/1/0 | 1886/493/0 |
| client_ticks.cpp | 0x404a00..0x404c3d | 2/0/0 | 572/0/0 |
| clientde_impl.cpp | 0x404c40..0x40dfcb | 252/31/3 | 23238/11898/437 |
| clientmgr.cpp | 0x40dfd0..0x4102b5 | 40/6/0 | 5512/3065/0 |
| clientshell.cpp | 0x410380..0x411c83 | 31/5/0 | 4397/1737/0 |
| cmoveabstract.cpp | 0x411c90..0x4122a8 | 10/0/0 | 1464/0/0 |
| collision.cpp | 0x4122b0..0x414cad | 19/9/3 | 2391/7437/636 |
| new? (after collision.cpp) | 0x414cb0..0x414f26 | 0/0/2 | 0/0/630 |
| concommand.cpp | 0x414f30..0x415cda | 19/2/3 | 2005/892/347 |
| console.cpp | 0x415ce0..0x416df8 | 24/7/3 | 1980/1796/350 |
| consolecommands.cpp | 0x416e00..0x417ca3 | 33/3/1 | 3257/176/102 |
| counter.cpp | 0x417cb0..0x417db9 | 8/0/0 | 205/0/0 |
| csbase.cpp | 0x417dc0..0x4187a4 | 30/0/0 | 2348/0/0 |
| de_file.cpp | 0x4187b0..0x41955e | 29/2/0 | 3307/28/0 |
| de_mainworld.cpp | 0x419560..0x41c513 | 21/9/0 | 4014/7975/0 |
| de_memory.cpp | 0x41c520..0x41c71c | 12/0/0 | 432/0/0 |
| de_objects.cpp | 0x41c730..0x41d2c6 | 11/3/1 | 598/2257/15 |
| new? (after de_objects.cpp) | 0x41d2d0..0x41d59c | 0/0/1 | 0/0/716 |
| de_smacker.cpp | 0x41d5a0..0x41db9b | 4/2/0 | 158/1350/0 |
| debugging.cpp | 0x41dba0..0x41dbd9 | 1/0/0 | 57/0/0 |
| demomgr.cpp | 0x41dbe0..0x41e402 | 11/1/0 | 1236/739/0 |
| dhashtable.cpp | 0x41e410..0x41ea7a | 24/1/0 | 1483/14/0 |
| dplaydriver.cpp | 0x41ea80..0x421277 | 53/8/0 | 7070/2694/0 |
| dsys_interface.cpp | 0x421350..0x42251a | 35/3/0 | 3691/608/0 |
| dtxmgr.cpp | 0x422520..0x422a42 | 2/1/0 | 489/814/0 |
| dutil.cpp | 0x422a50..0x423173 | 6/2/0 | 322/465/0 |
| new? (after dutil.cpp) | 0x422c50..0x42310c | 0/0/3 | 0/0/898 |
| engine_vars.cpp | 0x423180..0x4231f6 | 5/1/0 | 78/6/0 |
| errorlog.cpp | 0x423200..0x4232bb | 3/0/0 | 179/0/0 |
| ftclient.cpp | 0x4232c0..0x4234c6 | 5/1/0 | 172/314/0 |
| ftserv.cpp | 0x423730..0x4240bb | 14/4/1 | 1258/1278/19 |
| fullintersectline.cpp | 0x4240c0..0x42570b | 23/1/3 | 4950/255/502 |
| game_serialize.cpp | 0x425710..0x42729b | 7/4/0 | 2133/4611/0 |
| geomroutines.cpp | 0x4272a0..0x4274de | 0/1/0 | 0/574/0 |
| huffman.cpp | 0x4274e0..0x427d77 | 14/2/2 | 1440/588/301 |
| impl_common.cpp | 0x427d80..0x42c68a | 51/13/3 | 8622/5573/2851 |
| new? (after impl_common.cpp) | 0x428fe0..0x42912f | 0/0/1 | 0/0/335 |
| new? (after shellnet.cpp) | 0x42c380..0x42c652 | 0/0/1 | 0/0/722 |
| input.cpp | 0x42c690..0x42fd9d | 40/5/0 | 8212/5601/0 |
| interface_helpers.cpp | 0x42fda0..0x431135 | 7/4/2 | 2614/2104/187 |
| interlink.cpp | 0x431140..0x431439 | 4/0/0 | 746/0/0 |
| intersect_line.cpp | 0x431440..0x431a81 | 1/2/0 | 1/1593/0 |
| lasm.cpp | 0x431a90..0x433210 | 42/1/0 | 5520/232/0 |
| linesystem.cpp | 0x433210..0x433919 | 6/0/0 | 1764/0/0 |
| lmessage.cpp | 0x433920..0x4353ba | 28/9/4 | 4337/1717/543 |
| load_pcx.cpp | 0x4353c0..0x435562 | 1/1/0 | 389/18/0 |
| localdriver.cpp | 0x435570..0x435dcb | 15/3/0 | 1525/508/0 |
| lttimer.cpp | 0x435de0..0x435ebb | 5/0/0 | 185/0/0 |
| memorywatch.cpp | 0x435ec0..0x436061 | 2/0/0 | 414/0/0 |
| model.cpp | 0x436070..0x438c1b | 26/6/0 | 4093/6851/0 |
| moveobject.cpp | 0x438c20..0x43e725 | 20/17/0 | 1569/21495/0 |
| new? (after moveobject.cpp) | 0x43e730..0x43e79c | 0/0/1 | 0/0/108 |
| musicdriver.cpp | 0x43e7a0..0x43e8da | 3/0/0 | 301/0/0 |
| netmgr.cpp | 0x43e8e0..0x4417e4 | 55/12/0 | 4937/6666/0 |
| objectmgr.cpp | 0x4417f0..0x442644 | 41/0/0 | 3410/0/0 |
| packet.cpp | 0x442650..0x442e32 | 22/3/0 | 1843/183/0 |
| parse_world_info.cpp | 0x442e40..0x443172 | 7/0/0 | 775/0/0 |
| particlesystem.cpp | 0x443180..0x443b7b | 5/2/1 | 914/1343/244 |
| polygrid.cpp | 0x443b80..0x443d11 | 2/0/0 | 387/0/0 |
| predict.cpp | 0x443d20..0x4443ce | 1/3/0 | 43/1650/0 |
| ratetracker.cpp | 0x4443d0..0x444445 | 3/0/0 | 97/0/0 |
| render.cpp | 0x444450..0x44585a | 29/1/1 | 3915/737/277 |
| s_client.cpp | 0x445860..0x4491cc | 23/20/1 | 2461/11887/25 |
| s_concommand.cpp | 0x449320..0x449a3f | 16/1/0 | 1527/167/0 |
| s_net.cpp | 0x449a40..0x44c114 | 15/8/0 | 1966/8808/0 |
| s_object.cpp | 0x44c120..0x44d0f6 | 20/1/0 | 3256/727/0 |
| server_demo.cpp | 0x44d100..0x44d7b4 | 11/2/0 | 1049/594/0 |
| server_extload.cpp | 0x44d7c0..0x44dd08 | 6/0/0 | 1298/0/0 |
| server_extradata.cpp | 0x44dd10..0x44de6d | 4/0/0 | 324/0/0 |
| server_filemgr.cpp | 0x44de70..0x44e3bc | 11/1/0 | 1117/156/0 |
| serverde_impl.cpp | 0x44e3c0..0x455189 | 205/12/3 | 19114/6712/1005 |
| servermgr.cpp | 0x455190..0x458970 | 45/21/4 | 5230/8262/379 |
| setupobject.cpp | 0x458970..0x458f1c | 6/1/0 | 907/511/0 |
| shellbind.cpp | 0x458f20..0x459097 | 4/0/0 | 357/0/0 |
| shellnet.cpp | 0x4590a0..0x45ce41 | 26/13/0 | 5252/10563/0 |
| smoveabstract.cpp | 0x45ce50..0x45d8cc | 15/2/0 | 1691/861/0 |
| soundbuffer.cpp | 0x45d8d0..0x45e788 | 12/4/0 | 999/2692/0 |
| sounddata.cpp | 0x45e790..0x45e9ee | 3/0/0 | 586/0/0 |
| soundinstance.cpp | 0x45e9f0..0x46075d | 29/11/1 | 2288/4757/270 |
| soundmgr.cpp | 0x460760..0x4636a2 | 35/9/0 | 5764/5991/0 |
| soundtrack.cpp | 0x4636b0..0x463a05 | 0/2/0 | 0/839/0 |
| sprite.cpp | 0x463a10..0x463d12 | 4/0/0 | 738/0/0 |
| streamsim.cpp | 0x463d20..0x46431a | 16/1/0 | 1142/282/0 |
| stringmgr.cpp | 0x464320..0x4646d9 | 14/0/0 | 866/0/0 |
| tcpdriver.cpp | 0x4646e0..0x4670cd | 41/6/2 | 5489/4253/747 |
| text_mgr.cpp | 0x4670d0..0x467b73 | 10/2/0 | 1646/992/0 |
| timemgr.cpp | 0x467b80..0x467bcb | 3/0/0 | 60/0/0 |
| visit_pvs.cpp | 0x467bd0..0x4683b9 | 2/2/0 | 178/1822/0 |

### `SERVER.DLL`

| File | Blood II range | Functions a/b/c | Bytes a/b/c |
|---|---|---|---|
| animtracker.cpp | 0x10001000..0x100013ab | 9/1/0 | 897/42/0 |
| bindmgr.cpp | 0x100013ab..0x1000145d | 4/0/0 | 178/0/0 |
| classbind.cpp | 0x1000145d..0x100015c1 | 7/0/0 | 356/0/0 |
| classmgr.cpp | 0x100015c1..0x10001a43 | 11/0/0 | 1154/0/0 |
| collision.cpp | 0x10001a43..0x10003e13 | 22/14/1 | 2093/7060/15 |
| concommand.cpp | 0x10003e13..0x100047bb | 20/2/0 | 1555/917/0 |
| counter.cpp | 0x100047bb..0x1000485f | 5/1/0 | 133/31/0 |
| csbase.cpp | 0x1000485f..0x10005105 | 30/0/0 | 2214/0/0 |
| de_file.cpp | 0x10005105..0x10005b6f | 34/0/0 | 2666/0/0 |
| de_mainworld.cpp | 0x10005b6f..0x10007e0c | 22/7/0 | 3147/5714/0 |
| de_memory.cpp | 0x10007e0c..0x10007f30 | 8/0/0 | 292/0/0 |
| de_objects.cpp | 0x10007f30..0x1000890b | 16/3/0 | 1223/1300/0 |
| debugging.cpp | 0x1000890b..0x1000893d | 1/0/0 | 50/0/0 |
| dhashtable.cpp | 0x1000893d..0x10008e5c | 23/0/0 | 1311/0/0 |
| dplaydriver.cpp | 0x10008e5c..0x1000a7bc | 55/10/0 | 3871/2377/0 |
| dsys_interface.cpp | 0x1000a7bc..0x1000ae5d | 10/1/0 | 1479/218/0 |
| dutil.cpp | 0x1000ae5d..0x1000ae9e | 1/0/0 | 65/0/0 |
| engine_vars.cpp | 0x1000ae9e..0x1000aee4 | 6/0/0 | 70/0/0 |
| ftserv.cpp | 0x1000aee4..0x1000b6dd | 23/1/0 | 1828/213/0 |
| fullintersectline.cpp | 0x1000b77f..0x1000cc07 | 19/0/0 | 5256/0/0 |
| game_serialize.cpp | 0x1000cc07..0x1000e2c6 | 15/3/0 | 2834/2989/0 |
| geomroutines.cpp | 0x1000e2c6..0x1000e3a7 | 1/1/0 | 84/141/0 |
| huffman.cpp | 0x1000e3a7..0x1000ea5c | 19/3/0 | 1179/568/0 |
| impl_common.cpp | 0x1000ea5c..0x100110ed | 63/12/0 | 6610/3263/0 |
| interlink.cpp | 0x100110ed..0x1001134d | 4/0/0 | 608/0/0 |
| intersect_line.cpp | 0x1001134d..0x10011830 | 2/2/0 | 404/847/0 |
| lasm.cpp | 0x10011830..0x10012a5b | 39/2/0 | 3480/1171/0 |
| lmessage.cpp | 0x10012a5b..0x10013048 | 33/2/0 | 1453/64/0 |
| localdriver.cpp | 0x10013048..0x1001375f | 16/1/0 | 1630/185/0 |
| lttimer.cpp | 0x10013762..0x10013800 | 4/0/0 | 158/0/0 |
| model.cpp | 0x10013800..0x10015373 | 26/7/0 | 3401/3626/0 |
| moveobject.cpp | 0x10015373..0x10018506 | 17/16/3 | 1898/10628/165 |
| netmgr.cpp | 0x10018506..0x1001a2c8 | 64/3/0 | 5223/2613/0 |
| objectmgr.cpp | 0x1001a2c8..0x1001af58 | 42/0/0 | 3216/0/0 |
| packet.cpp | 0x1001af58..0x1001b322 | 20/0/0 | 970/0/0 |
| parse_world_info.cpp | 0x1001b322..0x1001b411 | 1/0/0 | 239/0/0 |
| ratetracker.cpp | 0x1001b411..0x1001b46b | 3/0/0 | 90/0/0 |
| s_client.cpp | 0x1001b46b..0x1001d5e3 | 44/6/0 | 5482/3086/0 |
| s_concommand.cpp | 0x1001d5e3..0x1001dbd5 | 17/1/0 | 1360/162/0 |
| s_net.cpp | 0x1001dbd5..0x1001ec6f | 18/4/0 | 1967/2283/0 |
| s_object.cpp | 0x1001ec6f..0x1001f995 | 22/2/0 | 2859/507/0 |
| server_demo.cpp | 0x1001f995..0x1001feec | 10/2/0 | 935/432/0 |
| server_extload.cpp | 0x1001feec..0x10020357 | 6/0/0 | 1131/0/0 |
| server_extradata.cpp | 0x10020357..0x10020486 | 4/0/0 | 303/0/0 |
| server_filemgr.cpp | 0x10020486..0x1002089b | 13/0/0 | 1045/0/0 |
| server_interface.cpp | 0x1002089b..0x100211b4 | 40/1/0 | 2283/46/0 |
| serverde_impl.cpp | 0x100211b4..0x10025d3a | 205/11/0 | 14499/4835/0 |
| servermgr.cpp | 0x10025d3a..0x10028997 | 55/15/0 | 5266/6091/0 |
| shellbind.cpp | 0x10028997..0x10028a96 | 4/0/0 | 255/0/0 |
| smoveabstract.cpp | 0x10028a96..0x10028e5f | 16/2/0 | 646/323/0 |
| sounddata.cpp | 0x10028e5f..0x10029038 | 3/0/0 | 473/0/0 |
| soundtrack.cpp | 0x10029038..0x100292ef | 2/1/0 | 501/194/0 |
| streamsim.cpp | 0x100292ef..0x10029670 | 18/1/0 | 909/150/0 |
| stringmgr.cpp | 0x10029670..0x10029943 | 13/0/0 | 723/0/0 |
| tcpdriver.cpp | 0x10029943..0x1002b84d | 42/5/0 | 6219/1727/0 |
| timemgr.cpp | 0x1002b84d..0x1002b881 | 3/0/0 | 52/0/0 |
| visit_pvs.cpp | 0x1002b881..0x1002bc5c | 6/1/0 | 856/131/0 |

### `D3D.REN`

The order of `D3D.REN` is not alphabetical at the start:
`drawmodel_tri`, `texstage`, `drawoverlays` and `drawpsys_tri` come
first, as in Shogo's `d3d.ren`.

| File | Blood II range | Functions a/b/c | Bytes a/b/c |
|---|---|---|---|
| new: D3D-N1 (model triangle drawers) | 0x10001000..0x100050e0 | 0/0/11 | 0/0/16608 |
| new? (after drawsprite.cpp) | 0x100050f0..0x100051d0 | 0/0/1 | 0/0/224 |
| drawmodel_tri.cpp | 0x100051d0..0x1000851f | 5/5/4 | 203/12553/1801 |
| new? (after common_init.cpp) | 0x10008610..0x1000898f | 0/0/1 | 0/0/895 |
| new? (after drawmodel_tri.cpp) | 0x10008f20..0x10008f60 | 0/0/1 | 0/0/64 |
| new: D3D-N2 (after texstage) | 0x10009000..0x10009430 | 0/0/4 | 0/0/1072 |
| drawoverlays.cpp | 0x10009430..0x1000ac10 | 2/2/0 | 288/5824/0 |
| texstage.cpp | 0x1000ac10..0x1000ae40 | 0/3/0 | 0/720/0 |
| drawpsys_tri.cpp | 0x1000aef0..0x1000c380 | 0/2/0 | 0/5264/0 |
| intersect_line.cpp | 0x1000c390..0x1000c650 | 0/1/0 | 0/704/0 |
| new: D3D-N3 (world polygon helpers) | 0x1000c650..0x1000e2b0 | 0/0/7 | 0/0/7263 |
| lmworld.cpp | 0x1000e2b0..0x1000fb60 | 1/1/1 | 32/976/5312 |
| d3d_matrix.cpp | 0x1000fb60..0x10010630 | 0/3/1 | 0/704/2064 |
| drawmodel.cpp | 0x10010630..0x10012d40 | 3/13/0 | 492/9505/0 |
| objlight.cpp | 0x10012d40..0x100131a0 | 0/2/0 | 0/1120/0 |
| common_draw.cpp | 0x100131a0..0x100159d0 | 5/7/0 | 235/10052/0 |
| common_init.cpp | 0x100159d0..0x10016430 | 6/6/0 | 856/2040/0 |
| common_stuff.cpp | 0x10016430..0x10016620 | 1/5/0 | 32/464/0 |
| conparse.cpp | 0x10016620..0x10016680 | 0/2/0 | 0/96/0 |
| counter.cpp | 0x10016680..0x100166d4 | 1/2/0 | 16/68/0 |
| new? (after counter.cpp) | 0x100166d4..0x10016880 | 0/0/3 | 0/0/428 |
| d3d_draw.cpp | 0x10016880..0x1001a448 | 13/8/3 | 5927/8252/1124 |
| d3d_skyobjects.cpp | 0x1001a448..0x1001bcf0 | 0/4/1 | 0/6311/128 |
| d3d_init.cpp | 0x1001bcf0..0x1001ded0 | 10/11/1 | 688/7288/704 |
| d3d_optimizedsurface.cpp | 0x1001ded0..0x1001e990 | 2/6/0 | 28/2736/0 |
| new? (after d3d_optimizedsurface.cpp) | 0x1001e990..0x1001ed10 | 0/0/1 | 0/0/896 |
| d3d_surface.cpp | 0x1001ed10..0x1001f5af | 3/9/0 | 144/2063/0 |
| d3d_texture.cpp | 0x1001f5b0..0x10022ae0 | 7/25/5 | 1332/10413/1869 |
| drawgouraud.cpp | 0x10022ae0..0x100241d0 | 1/4/1 | 4/5486/382 |
| drawlight.cpp | 0x100241d0..0x100246a0 | 0/1/0 | 0/1232/0 |
| drawlinesystem.cpp | 0x100246a0..0x10026080 | 2/3/0 | 128/6495/0 |
| drawmodelshadows.cpp | 0x10026080..0x10029b80 | 0/8/5 | 0/10409/4870 |
| drawobjects.cpp | 0x10029b80..0x10029e70 | 3/4/0 | 240/512/0 |
| new? (after drawobjects.cpp) | 0x10029e70..0x10029f70 | 0/0/1 | 0/0/256 |
| drawparticles.cpp | 0x10029f70..0x1002a0ff | 1/1/0 | 79/320/0 |
| new? (after drawparticles.cpp) | 0x1002a100..0x1002a150 | 0/0/1 | 0/0/80 |
| drawpolygrid.cpp | 0x1002a180..0x1002cd60 | 4/5/5 | 156/9859/1215 |
| drawsky.cpp | 0x1002cd60..0x1002e460 | 2/3/0 | 128/5760/0 |
| new? (after drawsky.cpp) | 0x1002e460..0x1002e7f0 | 0/0/4 | 0/0/912 |
| drawsprite.cpp | 0x1002e7f0..0x100307b0 | 3/3/0 | 80/8080/0 |
| new? (after d3d_init.cpp) | 0x100307b8..0x10032c60 | 0/0/1 | 0/0/9384 |
| drawworldmodel.cpp | 0x10032c60..0x10035fc0 | 3/3/0 | 256/12894/0 |
| gdenum.cpp | 0x10035fcc..0x100361f0 | 0/3/0 | 0/548/0 |
| lightmap.cpp | 0x100361f0..0x10036a64 | 0/3/0 | 0/2164/0 |
| lmpaging.cpp | 0x10036a64..0x10037760 | 0/4/0 | 0/3324/0 |
| new: D3D-N4 (world polygon drawers) | 0x10037760..0x1003da30 | 0/0/9 | 0/0/25296 |
| drawlightmaps.cpp | 0x1003da30..0x1003e1d0 | 0/4/0 | 0/1952/0 |
| modelanim.cpp | 0x1003e1d0..0x1003f200 | 0/4/0 | 0/4144/0 |
| new? (after modelanim.cpp) | 0x1003f200..0x1003f370 | 0/0/1 | 0/0/368 |
| tagnodes.cpp | 0x1003f3f0..0x10040760 | 1/6/1 | 4/4103/916 |
| new? (after tagnodes.cpp) | 0x10040760..0x100407e0 | 0/0/1 | 0/0/128 |
| worldtree.cpp | 0x100407e0..0x100408c8 | 1/2/0 | 16/216/0 |
| new: D3D-N5 (after worldtree) | 0x100408c8..0x10041070 | 0/0/2 | 0/0/1960 |

### `SOFT.REN`, `SOFTSND.DLL`, `IMA.DLL`

`SOFT.REN` and `IMA.DLL`: all functions are a1; the file map is
shogosrc's. `SOFTSND.DLL`: one file, `softsnd.cpp`
(0x10001000..0x10003ea0); 15 functions are changed and one (0x10003750,
37 bytes) is new.

## The Blood II-only code

### `D3D.REN`

Almost all class c bytes are in `D3D.REN`. `D3D.REN` has almost no new
strings (the only one is "X: %.3f, Y: %.3f, SX: %.7f, SY: %.7f").
Thus the names below come from the call graph, not from strings. They
are provisional.

| Block | Range | Functions, bytes | Evidence |
|---|---|---|---|
| D3D-N1 | 0x10001000..0x100050e0 | 11, 16,608 | Before `drawmodel_tri`. Two large drawers (0x10001000, 0x100026d0) and six helpers (0x100040a0..0x10004e30) that 0x10006993 in `drawmodel_tri` calls. Model triangle drawing. |
| D3D-N2 | 0x10009000..0x10009430 | 4, 1,072 | After `texstage`. 0x10009000 is `d3d_LightGouraudPoly` (see below). |
| D3D-N3 | 0x1000c650..0x1000e2b0 | 7, 7,263 | Between `intersect_line` and `lmworld`. D3D-N4 calls 0x1000c6c0. World polygon helpers. |
| D3D-N4 | 0x10037760..0x1003da30 | 9, 25,296 | After `lmpaging`. `drawlightmaps` (0x1003da30) calls the three large drawers 0x10037b60, 0x1003b0a0 and 0x1003c3f0. 0x1003b010 has callers in nine files. World polygon drawing (the lightmap passes). |
| D3D-N5 | 0x100408c8..0x10041070 | 2, 1,960 | After `worldtree`. |
| - | 0x100307b8..0x10032c60 | 1, 9,384 | One row. Probably the changed version of Shogo's 0x100260a8 (`drawsprite`); the call graph gives this pair. |

The other c functions of `D3D.REN` are in the files of the table above,
in runs of one to five functions.

#### The compiler is `icl-3.0`: a new survey (engine-d3d-new)

`D3D.REN` is compiled with Intel C/C++ 3.0, not 2.4 as Shogo's
`d3d.ren` (`progress/COMPILERS.md`, "The renderers"). The survey above
used the code of Shogo's binary, and the compilers are different. Thus
many of its b and c rows are not correct. When we compile shogosrc's
d3d sources with `icl-3.0` and the flags of its `d3d.dsp`:

| Survey class | Now identical to shogosrc's source | Changed (similar to a shogosrc function) | No partner |
|---|---|---|---|
| a (80 rows, 11,364 bytes) | 60 rows, 10,824 bytes | - | - |
| b (178 rows, 164,651 bytes) | 98 rows, 21,114 bytes | 80 rows, 143,537 bytes | - |
| c (77 rows, 86,219 bytes) | 17 rows, 7,206 bytes | 31 rows, 28,166 bytes | 29 rows, 50,847 bytes |

"Changed" is a row with a difflib ratio of at least 0.5 between its
mnemonics and the mnemonics of a function of the `icl-3.0` objects
(`out/scratch/engine-d3d/simmatch.py`). The ratio is approximate. The
data for each c row is in `progress/engine-blood2/D3D-c-icl30.csv`.

Thus the Blood II-only code of `D3D.REN` is about 51 KB, not 86 KB.
The findings:

* D3D-N1 is not new. It is Blood II's `DrawModelTrisReallyClose`
  (0x10001000; it uses the z push 7.0) and `DrawModelTrisClip`
  (0x100026d0), both changed, and the six clippers `ClipNear` ..
  `ClipFar` (0x100040a0 .. 0x10004e30), which are identical to
  shogosrc's source. The rows 0x10002342, 0x10003cf3 and 0x10004186 are
  parts of these functions, not function starts.
* The link order of `D3D.REN` is not the order of the files. The hot
  model draw functions are at the start of `.text`, and Shogo functions
  of one file are in different places (for example `ClipPoly`
  0x10009290, `d3d_XFormClipView` of `lmsurfaces.cpp` 0x1000c840,
  `d3d_SetTextureModulate` 0x10016750). `icl-3.0` has `proforder.exe`,
  which makes a link order from profile data. Thus the place of a
  function in `.text` does not tell its file. The `.data1` pools and the
  `.bss` order can tell the file.
* 0x100307b8 (9,384 bytes) is the changed `d3d_DrawSprite` (ratio
  0.48). It is for the package engine-d3d-changed.
* The large rows with no partner: 0x1000cae0 (6,096; now written, see
  "The Blood II files of `D3D.REN`"), 0x1000e680
  (5,312; now written), and D3D-N4: 0x10037b60 (7,588) and 0x10039904 (5,900; one
  function with 0x10037b60, now written),
  0x1003b0a0 (4,944), 0x1003c3f0 (5,696) (both now written). D3D-N4 is in the link place
  of Shogo's `lmsurfaces.cpp`, `lmworld.cpp` and `lmclip.cpp`.
* Many small "new" functions are Shogo inline functions that `icl-3.0`
  did not expand. They are now out-of-line copies with one caller. A
  static function that only its own file calls has only the register
  entry (eax, edx, ecx, then the stack). Thus the caller is in the same
  file.
* The names of static functions change the code of `icl-3.0` `/Qip`:
  with some names, a static function gets a stack entry, not the
  register entry. The Blood II files use names that give the retail
  code. These names are not the original names. The cause (shogosrc,
  2026-12-20): with `/Qip`, `icl` does not expand a function, and does
  not give it the register entry, when its name contains one of these
  words, in any case: init, abort, denied, err, exit, fail, fatal,
  fault, halt, interrupt, invalid, quit, rare, stop, timeout, trace,
  trap, warn. For example, `d3d_InitClipVertsLM` contains "init".
  `mcpcom -mIPOPT_trace=8` shows the decisions. Thus a retail function
  with the register entry does not have one of these words in its name.
* D3D-N2 (0x10009000, 656 bytes; the rows 0x10009160 and 0x100091e9 are
  parts of it) is Shogo's inline `d3d_LightGouraudPoly`
  (`drawgouraud.cpp`) as a function. 0x100378d0 is the same code for the
  lightmapped vertices (`d3d_LightLMPoly`). Both call `sqrt`
  (0x100411b0) and do not use `fsqrt`. Both are identical with
  `-mGLOB_opt_for_size=1` (see "The Blood II files of `D3D.REN`").

#### The Blood II files of `D3D.REN` (engine-d3d-new)

The Blood II-only functions are in `src/engine-blood2/d3d/`. The types
that shogosrc keeps in its `.cpp` files are in the `b2_*.h` headers of
this directory. Each file includes shogosrc's d3d headers by name
(`D3DRen.dsp` puts `src/engine/d3d` on the include path).

Since 2026-12-21 these files are in the `D3D.REN` build
(`src/engine-blood2/projects/D3DRen/D3DRen.dsp`). They replace
shogosrc's `lmsurfaces.cpp`, `lmworld.cpp` and `lmclip.cpp` (the
project does not compile these three files), and two functions of
shogosrc's `drawlightmaps.cpp` and one of `drawgouraud.cpp` (`#ifndef
BLOOD2` in the shogosrc file; Shogo's build does not change). The
functions are identical in the linked `D3D.REN` too.

| File | Range | Identical (bytes) | In place of | Evidence |
|---|---|---|---|---|
| `lmsurfaces.cpp` | 0x1000c650..0x1000e2b0 | 8 of 8 (7,263) | shogosrc's `lmsurfaces.cpp` | `d3d_XFormClipView` (0x1000c840) is identical to shogosrc's `lmsurfaces.cpp`. 0x1000cb80 is the changed `d3d_QueueLightmapPoly`, and it is the only caller of the others (Shogo's `lmsurfaces.cpp` inline functions and loops). |
| `lmworld.cpp` | 0x1000e2b0..0x1000fb60 | 2 of 3 (5,344) | shogosrc's `lmworld.cpp` | 0x1000fb40 is `d3d_FlushLMTexGroups`, the same source as shogosrc's (identical). 0x1000e2b0 is the changed `d3d_DrawLMTexGroups` (near), and it is the only caller of 0x1000e680, the static `d3d_DrawLMTexGroup` (register entry). The file also defines `g_pLMClipBuffer`. Shogo's `d3d_DrawLMPoly` of this file is in `drawlightmaps_new.cpp`. |
| `drawlightmaps_new.cpp` | 0x10037760..0x1003c3f0 | 5 of 5 (18,944) | shogosrc's `lmclip.cpp`, and the `d3d_DrawLMPoly` of `lmworld.cpp` | `d3d_DrawMultiPassPolies` (0x1003da30, shogosrc's `drawlightmaps.cpp`) is the only caller of the large drawers. 0x10037b60 is the changed `d3d_DrawLMPoly` (Shogo's `lmworld.cpp`), 13,488 bytes. 0x1003b0a0 is the changed `d3d_DrawLMOnlyPoly` (Shogo's `lmclip.cpp`). Blood II's clippers are inline functions, thus Shogo's `ClipLMNear` .. `ClipLMFar` are not in the link. |
| `drawpanlmpoly_new.cpp` | 0x1003c3f0..0x1003da30 | 1 of 1 (5,696) | the `d3d_DrawPanLMPoly` of `drawlightmaps.cpp` | 0x1003c3f0 is the changed `d3d_DrawPanLMPoly`. It is separate only for its inline option. |
| `lightlmpoly_new.cpp` | 0x100378d0..0x10037b60 | 1 of 1 (656) | the inline `d3d_LightLMPoly` of `drawlightmaps.cpp` | 0x100378d0 is Shogo's inline `d3d_LightLMPoly` as a function. In retail it is in the file of `drawlightmaps_new.cpp`. It is separate only for its size option. |
| `drawgouraud_new.cpp` | 0x10009000..0x10009290 | 1 of 1 (656) | the inline `d3d_LightGouraudPoly` of `drawgouraud.cpp` | 0x10009000 is Shogo's inline `d3d_LightGouraudPoly` as a function. With `BLOOD2`, shogosrc's `d3d_DrawGouraudPoly` calls it. |

The files are not merged. The options of each file are different (see
below), and one file cannot give the retail code of all its functions.
`D3DRen.dsp` gives the options bare on the `# ADD CPP` line of each
file: `icl` ignores the `-mIPOPT_...` and `-mGLOB_...` options in
`/Qoption`.

Three names in the Blood II files are shogosrc's names of out-of-line
copies in other objects of the link:

* `sb_Allocate` (0x10008ec0): `d3d_QueueTexturePass` calls the
  out-of-line copy. The link takes the copy (COMDAT) of
  `drawoverlays.obj`.
* `d3d_ProjectTLVert` (0x1000aaf0, shogosrc's `drawlinesystem.cpp`):
  the inline clippers of `b2_lmclip.h` call it (`d3d_ProjectClipVert`
  there is a cast to its `TLVertex`, which has the layout of
  `ClipVert`).
* `d3d_GetPolyVertices` (0x10008f20; shogosrc's `drawworldmodel.cpp`).

The size option: `/O1` gives `mcpcom` the option
`-mGLOB_opt_for_size=100`. With this value, `icl` makes an ebp frame
in `d3d_LightLMPoly` and `d3d_LightGouraudPoly`, and pushes the
argument of `sqrt`. Retail has no frame pointer and keeps the argument
slot in the frame. The value 1 gives the retail code. The value 0
(`/O2`, `/Ot`) adds alignment padding in the loops, and retail has none.
Thus `lightlmpoly_new.cpp` and `drawgouraud_new.cpp` use
`-mGLOB_opt_for_size=1`. But `d3d_DrawLMPoly`, in the same retail file
as `d3d_LightLMPoly`, has the ebp frame of the value 100. Thus
`d3d_LightLMPoly` is in a separate file. `#pragma optimize`
does not change the result. A possible cause: Blood II compiled
`D3D.REN` with profile feedback, and the profile made `icl` optimize the
hot functions for speed (the link order agrees). This is not proved.

The register entries: in retail, the calls of extern functions in the
same file (for example `d3d_TransformToView`, `d3d_LightLMPoly`,
`d3d_SetPolyLMTexture`) push the arguments. Only the static functions
have a /Qip register entry. Our `icl` gives a register entry to an
extern function that has a caller in the same file. The Blood II files
prevent this with `STACK_ENTRY_ONLY` (takes the address of a parameter)
where it does not change the code, or else with a call through a
constant function pointer (`drawlightmaps_new.cpp`). This also agrees
with profile feedback, but it is not proved.

The inline option: `d3d_QueueLightmapPoly` (0x1000cb80) expands the
inline `d3d_XFormClipTL` with its six clippers, `TL_MatVMul_InPlace_H`,
an inline copy of `d3d_QueueTexturePass` (with two `sb_Allocate`) and
`d3d_CopyDWords`. It does not expand `d3d_SetPolyLMTexture` or the
static functions. With the default total, `icl` stops before the far
clipper. With `-mIPOPT_inline_max_total_stats=2700` it expands the
retail set (3000 is too large). Also, the out-of-line
`d3d_QueueTexturePass` (0x1000c650) calls the out-of-line `sb_Allocate`
(0x10008ec0), but the inline copy expands it. Thus the file
has `sb_Allocate` as a function and `sb_AllocateInline` as the inline
function. Both results agree with profile feedback: `icl` expanded the
hot path (no clip planes) and not the cold path (clip planes). The link
takes `sb_Allocate` from the out-of-line copy in `drawoverlays.obj`. With
the debug flags (`/Z7 /Oy-`), `icl` expands all the calls in that file
and writes no copy. Thus in the debug variants (`BLOOD2SRC_DEBUG`),
`b2_lmsurfaces.h` makes `sb_Allocate` a name for `sb_AllocateInline`.

`d3d_DrawLMOnlyPoly` (0x1003b0a0, `drawlightmaps_new.cpp`) expands the
same inline `d3d_XFormClipTL`, but it calls the array constructor of
`ClipVert` (0x100050e0). Thus the clip types and the inline clippers
are in the shared header `b2_lmclip.h`. With
`-mIPOPT_inline_max_total_stats` 2,450 to 2,600, `icl` gives the retail
code. With 2,650 or more, it also expands the array constructor. The
total of `d3d_DrawLMPoly` must be 2,500 to 3,500. Thus the file uses
2,500. `-mIPOPT_trace=8` shows the steps: in its first pass, `icl`
examines the calls of a function in the order of the callee entries
(the inline functions in the order of the file, then the array
constructors). It does not expand a call when the expanded statement
count of the caller ("inl stmt cnt") plus the statement count of the
callee is more than the total. For example, `d3d_DrawLMOnlyPoly` has
2,589 statements after the clippers, and the array constructor has 13.
Thus 2,600 does not expand the constructor and 2,650 does. `icl` does
not stop at the first call that it does not expand.

`d3d_DrawPanLMPoly` (0x1003c3f0) is Shogo's `drawlightmaps.cpp`
function with a console print (see `docs/RETAIL_BUGS.md`). It expands
`d3d_XFormClipLM` once and calls the array constructor of `LMVert`.
This is the retail code only with a total of 1,700 to 2,000. One file
cannot give the totals of `d3d_DrawLMPoly`, `d3d_DrawLMOnlyPoly` and
`d3d_DrawPanLMPoly`. Thus `d3d_DrawPanLMPoly` is in the separate
file `drawpanlmpoly_new.cpp`, and the inline functions of `LMVert` are
in the shared header `b2_lmvclip.h`. Two causes are possible. Blood II
compiled `D3D.REN` with profile feedback (as above), or the three
functions are in three files, as in Shogo (`lmworld.cpp`, `lmclip.cpp`
and `drawlightmaps.cpp`). The link order does not tell the file (see
above). This is not known.

`d3d_BindTexture` (inline, `b2_lmvclip.h`): retail tests the texture
list in a temporary register, and goes directly to the "else if" when
the list is empty. Only `pList = pTexture->m_pRenderData; pData = pList
? d3d_FindTextureData(pList, stage) : NULL;` gives this code (also
`pData = NULL; if (pList) pData = ...`). This makes `d3d_DrawLMPoly`
identical (before: near, 3 instructions). The same change can help
shogosrc's `d3d_DrawPanLMPoly` and `d3d_DrawMultiPassPolies` (near in
`d3d_BindTexture`).

`progress/engine-blood2/d3d-new.csv` has one row for each Blood II-only
function (address, size, file, symbol, status). The scoreboard
(`build/progress.sh`) scores them in the linked `D3D.REN`.
`build/score_d3d_new.py [objdir]` scores only these rows, object by
object, with `ext/tools/fndiff.py` at the retail address (the objects
of `build/compile.sh D3DRen`; faster when only these files change). All
the files compile with `/O1 /Qip` and these options (`D3DRen.dsp`):
`lmsurfaces.cpp` `-mIPOPT_inline_max_total_stats=2700`, `lmworld.cpp`
`-mIPOPT_inline_max_total_stats=2500` (2,300 to 2,600),
`drawlightmaps_new.cpp` `-mIPOPT_inline_max_total_stats=2500` (2,500 to
2,600 give the same code), `drawpanlmpoly_new.cpp`
`-mIPOPT_inline_max_total_stats=2000` (1,700 to 2,000),
`lightlmpoly_new.cpp` and `drawgouraud_new.cpp`
`-mIPOPT_inline_max_stats=4 -mGLOB_opt_for_size=1`. No file has a
stand-in function or a staging define (`B2_D3D_STAGING` is gone).

0x1000cae0 is not one function of 6,096 bytes. It is a static function
of 160 bytes (`d3d_SetTLVertsLMUV`, the same code as 0x1000ca40) and
the changed `d3d_QueueLightmapPoly` at 0x1000cb80 (5,936 bytes).
Also, 0x10037b60 and 0x10039904 are one function of 13,488 bytes, the
changed `d3d_DrawLMPoly`. 0x10039904 is in an instruction of its second
copy of the inline clippers.

0x1000e680 is the static `d3d_DrawLMTexGroup` of `lmworld.cpp`. Blood II
uses `ClipVert verts[80]`, `d3d_GetPolyVertices` and the inline
`d3d_XFormClipTL` of `b2_lmclip.h`. The inline `d3d_SetTLVertUV` must
write u first and v second in the source: icl then writes v first, as
retail does. `d3d_DrawLMTexGroups` (0x1000e2b0) is near: the code has
the same shape, but pNext is not in a register. Shogo's copy is also a
near.

`SharedTexture` is now in `b2_lmclip.h` for all the Blood II files
(`m_pRenderData` at +0x08, the group table at +0x18, `m_bTranslucent`
at +0x30).

All the large Blood II-only rows are written, and they are in the
build.

#### The Blood II forms in shogosrc's `D3D.REN` files

Many `D3D.REN` functions have the behaviour of Shogo's function but not
its source form. Their Blood II form is in shogosrc's file, in `#ifdef
BLOOD2`. Shogo's build compiles the same code as before.

These source forms gave the retail code. Try them first for a near
function:

* The polygon drawers (`d3d_DrawPanPoly`, `d3d_DrawGouraudPoly`,
  `d3d_DrawPolyFlat`, `d3d_DrawPolyFillInfo`, `d3d_DrawSkyPoly`) expand
  the six clippers, the transform and the bank code. Shogo calls them.
  The clippers are those of `b2_lmclip.h`, and the inline
  `d3d_BindTexture` is in `b2_bindtexture.h`. The option
  `-mIPOPT_inline_max_total_stats=2500` is necessary. The larger size
  does not mean that Blood II draws more.
* A small inline function that takes the address of a local vector
  gives the retail stack addresses and stores.
* The type of a local changes its stack address: a structure
  (`DVector`) and an array (`float[3]`) get different places. The
  order of the declarations does not change the addresses.
* A value that retail reads one time is a local variable (the surface
  flags in `d3d_TagAndDrawWorld`).
* A value that retail reads many times has no local pointer (the vertex
  in `d3d_ProcessLight`).
* The order of the operands of `&` (`g_ClipFlags & (1 << j)`) selects
  the registers.
* The arm of an `if` that is next to the test in retail is the first
  arm of the source.

Three rows of the function table have a wrong boundary or name:

* `d3d_DrawGouraudPoly` is one function of 5,632 bytes. The table has
  the rows 0x10022ae0 and 0x10023f62.
* 0x1001a440 is `d3d_DrawSkyPoly`.
* `d3d_LightModel` (0x10010840) has 1,038 bytes. The next function
  starts at 0x10010c50.

### `CLIENT.EXE`: no new code

Package engine-client-new (2026-12-20) examined each of the 53 class c
rows of `CLIENT.EXE`. **None of them is Blood II-only code.** Each row
is one of these:

* The start of a Shogo function whose next row (from a data pointer)
  the survey paired. The function list cut the function in two.
* The inside of a function (a data pointer or a jump target).
* A function of shogosrc that Shogo's compiler expands inline (or that
  Shogo's linker folds with another copy), and that Blood II's
  compiler (`msvc-5.00-7303`) or linker keeps as a function.

The `note` and `shogo_symbol` columns of `progress/engine/CLIENT.csv`
give the result for each row. "Identical" and "near" are the result of
shogosrc's source (2026-12-20) with `msvc-5.00-7303` `/O2 /G5`, scored
with `fndiff.py` at the retail address.

The ten ranges that the survey gave as certain new code:

| Range | Bytes | Function (shogosrc file) | Status |
|---|--:|---|---|
| 0x414cb0..0x414f26 | 630 | `DoInterObjectCollisionResponse` (`collision.cpp`). 0x414e45 is inside it. | Near (x87 order). No declaration count from 0 to 48 helps. |
| 0x41d2d0..0x41d59c | 716 | `MatMul` (SDK `matrix_ops.h`). `msvc-5.00-7303` does not expand it, and the linker keeps the copy of `de_objects.obj`. | Identical with `src/engine-blood2/shared/de_objects_b2.cpp` (a declaration count). |
| 0x428540 | 609 | `gr_GetPerpendicularVector` (`impl_common.cpp`) | Identical. |
| 0x428fe0..0x42912f | 335 | `ci_SetupRotationFromMatrix` (`impl_common.cpp`) | Near (registers). |
| 0x42b1e0 | 1,642 | `ic_UncompressRotation` (`impl_common.cpp`) | Near: the frame is 4 bytes larger, so more stack offsets have 32 bits. The `SERVER.DLL` copy (0x10010232) is identical. |
| 0x42ba60 | 600 | `ci_AlignRotation` (`impl_common.cpp`) | Near (3 instructions with some declaration counts). |
| 0x42c380..0x42c652 | 722 | `IC_Matrix::Mul` (`impl_common.cpp`, an inline method) | Near. |
| 0x445230 | 277 | `r_InitRender` (`render.cpp`). 0x445345 is inside it: the function is 1,014 bytes. | Near: one instruction (`cmp edi,eax` for `test eax,eax` after `g_RenderStruct.Init`). |
| 0x454080 | 448 | `si_TiltToPlane` (`serverde_impl.cpp`) | Near. The `SERVER.DLL` copy (0x10025322) is identical. |
| 0x454a60..0x454d8d | 813 | `si_SetObjectFilenames` (`serverde_impl.cpp`). 0x454c49 and 0x454d49 are inside it. | Near: retail calls two `CPacket::WriteType` copies that our compile expands (shogosrc has the same note for Shogo). |

The other real function starts among the c rows:

| Address | Function | Status |
|---|---|---|
| 0x40c0f0, 0x40c480, 0x40c510 | `cis_BlitSolidColor`, `cis_BlitNormal`, `cis_BlitTransparent` (`clientde_impl.cpp`) | Near (also near in shogosrc for Shogo). |
| 0x414500 | `PushOutOfPlanes` (`collision.cpp`, an inline function) | Near. |
| 0x416f00 | `con_ModelDirAdd` (`consolecommands.cpp`) | Identical. |
| 0x41c9d0 | The start of `pg_LinkIntoWorld` (`de_objects.cpp`) | Near. |
| 0x422c50, 0x422dc0, 0x423060 | `du_PanUpdate`, `du_RotateUpdate`, `du_WarbleUpdate` (`dutil.cpp`) | Near. |
| 0x423860 | The start of `fts_AddFile` (`ftserv.cpp`) | Near. |
| 0x42517c | The start of `i_TestWorldModels` (`fullintersectline.cpp`) | Identical. |
| 0x4274f0, 0x427920 | `CHuffNode::Load` (changed), `CCompressTable::Uncompress` (near) (`huffman.cpp`) | - |
| 0x434380 | `LMessageImpl::WriteByte` (`lmessage.cpp`) | Near: one instruction (the order of base and index in the store of the expanded `CPacket::WriteType`). Not a tie. |
| 0x435dd0 | `CMoArray<DBYTE>::GetArray` (3 bytes), which `CLocalDriver::GetPacket` calls | See `src/engine-blood2/shared/localdriver_b2.cpp`. |
| 0x43e730 | `_CVector<float>::Norm` (an inline, from `moveobject.obj`) | Near. |
| 0x443280 | The start of `ps_AddParticles` (`particlesystem.cpp`) | Changed (772 bytes; shogosrc 764). |
| 0x444e40 | `GetRendererTextureMemory` (`render.cpp`) | The same code. |
| 0x445df0 | The start of `sm_TellClientToPreloadStuff` (`s_client.cpp`) | Changed. |
| 0x455330 | The start of `CServerMgr::Init` (`servermgr.cpp`) | Changed. |
| 0x4600f0 | `C3DSoundInstance::Preupdate` (`soundinstance.cpp`) | Identical. It is the same code as `CAmbientSoundInstance::Preupdate` (0x45fb10). Shogo's linker folds the two; Blood II's does not. |

Thus the 12,654 bytes of class c in the counts above are all Shogo
code. The Blood II differences in `CLIENT.EXE` are changes to Shogo
functions (class b), not new functions.

### `SERVER.DLL`

Five rows, 183 bytes. None is new code:

| Address | Function | Status |
|---|---|---|
| 0x10001d5c | The start of `ReallyClassifyPointsGeneric` (`collision.cpp`) | Near. |
| 0x1001375f | `CMoArray<DBYTE>::GetArray`, for `CLocalDriver::GetPacket` | See `localdriver_b2.cpp`. |
| 0x100173b0 | The start of `CheckIntersectOnMovement` (`moveobject.cpp`) | Changed. |
| 0x10017889 | `IsWorldModel` (`moveobject.cpp`; Shogo has it at 0x100175ed, 52 bytes) | Identical with `src/engine-blood2/shared/moveobject_b2.cpp`. |
| 0x100180f1 | Inside the function at 0x10017dfd | - |

Blood II adds no file and no function to `SERVER.DLL`.

### The Blood II changes found

These are the differences between the Blood II engine and shogosrc's
source that we found. Since the import (package 5), they are in the
shared files in `#ifdef BLOOD2` blocks that keep the line numbers, or
in headers that our projects give with `/FI`
(`src/engine-blood2/README.md`). They do not change Shogo's build.

| Where | Difference | Kind |
|---|---|---|
| `moveobject.cpp` | `HasWorldModel` gives a `DBOOL` (char), not a `BOOL`. The AvP2 engine has the same form (`LTBOOL`). | Source |
| `moveobject.cpp` | `MoveObject` compares `fabs(delta.x)` (and y, z) with `0.001f`, not `0.001`: retail `SERVER.DLL` has a float constant (`ext/tools/fpconst.py`). shogosrc has the same form since 9562dce: no `BLOOD2` block now. | Source |
| `soundinstance.cpp` | `CSoundStream::ReadData` reads `m_pSoundBuffer->m_dwDataEnd` three times. shogosrc 8c4df4e uses a local for Shogo; Blood II's 0x45ebb0 is identical only with the older form. | Source |
| `s_concommand.cpp` | In `CLIENT.EXE`, `sm_InitConsoleCommands` (0x449960) gives the console state `operator new` (0x41c720) and `operator delete` (0x417bf0), as `consolecommands.cpp` does. The image has no `sm_ConsoleAlloc` and `sm_ConsoleFree`. `SERVER.DLL` has them (0x1001d5e3, 0x1001d5ee). | Source |
| `lib/RezMgr/rezmgr.cpp` | The TRACE of `CRezDir::Load` is on (a comment in shogosrc). It is the reference that makes the linker take Lith's `dprintf.obj`, after `basehash.obj`. shogosrc puts a TRACE in `CRezMgr::OpenAdditional` for Shogo's order. | Source |
| `shared/collision_b2.h` | 36 declarations before the includes (1 before the synchronization to 25dcd08): `DoesBoxIntersectBSP` (Client 0x413000, server 0x10002706), `DoesSegmentIntersectBSP` (Client 0x412c90, server 0x10002393), `ReallyClassifyPointsGeneric` (Client 0x412440, server 0x10001d5c). | Tie |
| `localdriver.cpp` | The projects give `/Od /Ob1 /Gf` (Client: `/Oi`; server: `/Os`), and the file has no `#pragma optimize` at its start. With `/Od /Ob1` the compiler expands the inline functions in the unoptimized code; `#pragma optimize("", off)` below `/O2` does not. Thus the constructor and the destructor of `CBaseDriver` are expanded in `CLocalDriver`. `#pragma optimize("gty", on)` at the end of the file optimizes the template functions and does not expand them: `CLocalDriver::GetPacket` calls `CMoArray<DBYTE>::GetArray`. Each function of the file is identical in both binaries. | Source |
| `fullintersectline.cpp` | The projects give `/Od /Os /Ob1 /Gf`; no `#pragma optimize` at the start. The empty constructor of `_CVector` is expanded, and the static initializers are the empty retail form. In unoptimized code the compiler puts the local variables in the frame in the order of a hash of their names, thus the names are evidence: `pWorld`, `invVV`, `dot`, `vDir`, `pObjLink`. Each function of the file is identical in both binaries. | Source |
| Many files of `client/` and `shared/` | A round on the near functions. Blood II's source differs from shogosrc's in small forms. Retail keeps the result of a call in a local variable (`cmp eax,ebx`, not `test eax,eax`; `CDPlayDriver2`), and flags in a local variable (`mov r,[m]` and `test r,N`, not `test [m],N`; `FindSoundInstance`, `SoundStreamThread`). It uses a `BOOL` where shogosrc has a `DBOOL` (`dsi_SetupMessage`, `ic_CompressRotation`), early returns (`sm_DemoRecordPacket`, `ShouldSendToClient`), and an unsigned loop index. `CSoundMgr` has an inline accessor that gives `m_bCommitChanges` as a `BOOL`. `CPacketRef` variables are at the top of `OnLoadWorldPacket` and `ftc_ProcessPacket`. `DoEndWorld` clears +0x1a0 at the end. | Source |
| `s_net.cpp` | `sm_AllocateMessage` does not count the messages. It sets the count to `m_Clients.m_nElements` after the loop (`RETAIL_BUGS.md`). | Source |
| `impl_common.cpp`, `lmessage.cpp`, `huffman.cpp`, `model.cpp`, `shellnet.cpp`, `interface_helpers.cpp`, `particlesystem.cpp` | Unused declarations before 9 functions, Client only. We compiled each file with 0 to 14 declarations and took the counts that give the most identical functions. | Tie |
| `clientde_impl.cpp` | The Client has its own `ci_GetVarValueFloat` (0x408ea0) and `ci_GetLightRadius` (0x40aab0). Shogo's table uses the functions of `render.cpp` and `serverde_impl.cpp`. 2 unused declarations before them keep `ci_SetListener` (0x4086f0) identical. | Source and tie |
| `impl_common.cpp` | `ic_ReadCompPos` has no test of the world (`if (!pWorld)`). With shogosrc's `DLERP` form (shogosrc 1c5c483, after the import), it is identical in both binaries. | Source |
| `tcpdriver.cpp` | The message "gethostbyname() returned NULL in tcp_BuildSockaddrFromString" ends in a newline. shogosrc has the same form since 25dcd08: no `BLOOD2` block now. | Source |
| `ftserv.cpp` | `fts_ProcessPacket` (`CLIENT.EXE` 0x423c50) has the older form: the `CTS_DATARECEIVED` arm returns `TRUE` after its test, and `return FALSE` is after the chain. shogosrc a2843da writes one if/else chain in which each arm returns (for Shogo's `server.dll`). Blood II's `SERVER.DLL` copy (0x1000b2f2) is identical with shogosrc's form. Thus `BLOOD2` and `LT_CLIENT_BUILD`. | Source |
| `de_mainworld.cpp` | In `SERVER.DLL`, `w_TransformWorldModel` (0x10007b5d) has no parentheses around `m_Dist` in `planePt`. shogosrc 398c6e3 adds them (Shogo's x87 order). Blood II's `CLIENT.EXE` copy keeps shogosrc's form. Thus `BLOOD2` and `LT_SERVER_BUILD`. Since shogosrc b6bb2d1 (`GetMsg` of `packet.h`) the server copy is near with each form. | Source |
| `shared/s_client_b2.h` | 2 declarations before the includes, Client build only (6 before the synchronization to b6bb2d1): `sm_TellClientToPreloadStuff` (Client 0x445df0) and the out-of-line `GetSpaceLeft` (Client 0x446210). | Tie |
| `shared/serverde_impl_b2.h` | 4 declarations before the includes, server build only (2 before the synchronization to 619bae6, 8 before b6bb2d1): `si_AnyPointBehind` (server 0x1002379f) and `si_AnyPointInFront` (server 0x10023756). | Tie |
| `shared/lmessage_b2.h` | 12 declarations before the includes in the Client build, 10 in the server build (since b6bb2d1): `LMessageImpl::ReadRawFL`, `ReadObjectFL`, `ReadCompVectorFL`, `ReadCompRotationFL` (Client 0x433d90, 0x433dd0, 0x433fb0, 0x434260), `lmsg_AfterRead` (server 0x10012a8e). | Tie |
| `shared/packet_b2.h` | 10 declarations before the includes, Client build only (since b6bb2d1): `CPacket::AddPacket` (Client 0x442950). | Tie |
| `shared/de_mainworld_b2.h` | 14 declarations before the includes, server build only (since b6bb2d1): `w_InitLightTable` (server 0x1000723c), `w_InitLightGrid` (server 0x10007152). | Tie |
| `shared/shellnet_b2.h` | 9 declarations before the includes, Client build only: `OnMessageGroupPacket` (Client 0x459440). | Tie |
| `shared/ftserv_b2.h` | 8 declarations before the includes, server build only: `fts_ProcessPacket` (server 0x1000b2f2). | Tie |
| `shared/s_net_b2.h` | 10 declarations before the includes, server build only: `OnSoundUpdatePacket` (server 0x1001e98d). | Tie |
| `clientde_impl.cpp` | 2 unused declarations before `cis_Backup` (Client 0x40de60; 5 before the synchronization to b6bb2d1). A count before the includes cannot keep `cis_Backup` and `ci_SetListener` (0x4086f0) identical together. | Tie |
| `clientde_impl.cpp` | `ci_CreateColor` had the form before shogosrc 24d83a2 (one expression, no `SETRGB`): only with it was `ci_DrawSurfaceSolidColor` (Client 0x40bfe0) identical. shogosrc f61aecf (the three ftol results in an array) also gives it: no `BLOOD2` block since b6bb2d1. Near since the Client has its own `ci_GetLightRadius`: see `ci_DrawSurfaceSolidColor` below. | Source |
| `soundmgr.cpp` | `CSoundMgr::SetListener` (Client 0x463150) gets the up vector with `VEC_CROSS`. shogosrc d5336bd writes the cross product in parts (Shogo's x87 order). | Source |
| `c_util.cpp` | `cm_TagUsedTextures` (Client 0x402190) uses the unsigned `i` for the loop of the global pans: the compare is `jb`, not `jl`. | Source |
| `lithshared/DSndMgr/dsndmgr.cpp` | `__FILE__` is `C:\proj\DSndMgr\DSNDMGR.CPP`, not `D:\...`. `build/build.mk` gives `BLOOD2` to this library through the `CL` environment variable. | Source |
| `shared/de_objects_b2.h` | 18 declarations before the includes: `MatMul` (Client 0x41d2d0). | Tie |
| `shared/impl_common_b2.h` | Before the includes: 12 declarations in the Client build, 4 in the server build (11, server only, before the synchronization to b6bb2d1). In `impl_common.cpp` (server build only): 2 declarations before `ic_UncompressSuperRotation` and 4 before `ic_GetFileList`. `quat_ConvertFromMatrix` (Client 0x429970, server 0x1000f670), `ci_EulerRotateX` (Client 0x429ad0), `PhysicsLT::GetStandingOn` (server 0x1000ee88), `gr_GetPerpendicularVector` (server 0x1000efec), `ic_UncompressSuperRotation` (server 0x10010095), `ic_GetFileList` (server 0x100108d9). | Tie |
| `launch/launch.h`, `RezFind.cpp`, `cdcheck.cpp` | `LAUNCH.DLL` has Blood II's names: `blood2.rez`, `blood2`, `%c:\data\blood2.rez`, `%c:\GAME\BLOOD2.EXE`, the title `Blood2`, the registry key `Blood2` (the `LAUNCH_*` names of `launch.h`). | Source |
| `launch/cdcheck.cpp` | `FindCd` gives `chCdRom != 0`. `ExistFile` keeps the result of `OpenFile` in a local. `FindCdRomDrive` is Blood II-only ("`LAUNCH.DLL`", below). `FindCdRom` looks at the drives with a `while` loop, and has a file buffer in each block. | Source |
| `launch/launch.cpp` | Blood II's `GetLithTechCommandLine` is an older form: no `CheckCd`, the rez files are not inside the tests, `nCount` for `nArgs`. `ReadSettings` keeps the "Save Commands" flag in a local. | Source |
| `launch/RezFind.cpp` | The test of the CD (`%c:\data\blood2.rez`) is not inside the test of the rez directory. | Source |
| `lithshared/RegMgr/regmgr.cpp` | `REGMGR_DELETE_TRUE` (the Blood II build of `launch/regmgr.cpp` defines it): `DeleteApp`, `DeleteSubKey` and `DeleteUnderSubKey` return `TRUE` and do not look at the result of `RegDeleteKey`. | Source |
| `launch/cdcheck.cpp`, `launch/launch.cpp` | The names of some locals, and two blocks: a Debug build puts the locals in the frame in the order of a hash of the name (`progress/COMPILERS.md`, "`LAUNCH.DLL`: the frame of a Debug build"). | Frame |

### The import (package 5)

`src/engine/` is shogosrc's `src/engine/` at c06bfde, as it is, with
`src/lithshared/` (StdLith, Lith, DSndMgr) and seven support headers in
`src/Shogo/AppHeaders/`. Blood II's projects are in
`src/engine-blood2/projects/`. The scores (2026-12-21):

| Binary | Compiler | Identical | Near | Unwritten | Unplaced | Identical bytes |
|---|---|--:|--:|--:|--:|--:|
| `CLIENT.EXE` | VC5 SP3 `/O2 /G5` | 1,823 | 341 | 25 | 18 | 51.5% |
| `SERVER.DLL` | VC5 SP3 `/O1 /G5` | 1,205 | 165 | 6 | 16 | 62.8% |
| `D3D.REN` | `icl-3.0` `/O1` | 245 | 72 | 41 | 12 | 29.1% |
| `SOFT.REN` | `icl-3.0` `/O2` | 216 | 65 | 20 | 8 | 22.7% |
| `SOFTSND.DLL` | VC5 SP3 `/O2` | 42 | 21 | 0 | 12 | 23.6% |
| `IMA.DLL` | VC5 SP3 `/O2` | 67 | 6 | 0 | 0 | 80.1% |
| `LAUNCH.DLL` | VC5 SP3 Debug | 16 | 9 | 16 | 0 | 28.5% |

`D3D.REN` has Blood II's form of the lightmapped world (2026-12-21):
the files of `src/engine-blood2/d3d/` ("The Blood II files of
`D3D.REN`") replace Shogo's `lmsurfaces.cpp`, `lmworld.cpp`, `lmclip.cpp`
and some functions of `drawlightmaps.cpp` and `drawgouraud.cpp`. Before
this change the score was 230 identical, 74 near, 58 unwritten, 21
unplaced, 15.0% (38,805 bytes); now 76,804 bytes are identical. The
scoreboard lost two rows of 16 bytes (`sub_1000cad0`,
`sub_1000cb70`). They were not functions: the old function list cut
0x1000ca40 and 0x1000cae0 (160 bytes each) into 144 and 16 bytes, and
it paired the last 16 bytes with a static initializer of the same
bytes. Now the two functions are identical with all their 160 bytes.
The other functions of `D3D.REN` keep Shogo's form of the functions
that Blood II changed (near).

`LAUNCH.DLL` after Blood II's form (2026-12-21, "`LAUNCH.DLL`"
below): 28 identical of 28, 100%. The game ships it.

### The synchronizations

The engine follows shogosrc. One synchronization applies shogosrc's
`git diff <last> <new> -- src/engine src/lithshared` with `git apply
--3way` (`src/engine-blood2/README.md` gives the steps).

| Date | shogosrc | Note |
|---|---|---|
| 2026-12-21 | c06bfde | The import. |
| 2026-12-21 | 8c4df4e, then dced115 | 49 + 7 files. No file added, removed or renamed. Two conflicts with Blood II blocks (`impl_common.cpp`, `moveobject.cpp`): shogosrc now has those forms itself. |
| 2026-12-21 | 25dcd08 | 40 files. No file added, removed or renamed. One conflict with a Blood II block (`tcpdriver.cpp`): shogosrc now has that form itself. The `#line` numbers of `soundinstance.cpp` changed (shogosrc removed two comment lines above the block). |
| 2026-12-21 | 619bae6 | 15 files. No file added, removed or renamed. No conflict with a Blood II block. |
| 2026-12-21 | b6bb2d1 | 20 files. No file added, removed or renamed. Two conflicts: the comment of `ic_ReadCompPos` (`impl_common.cpp`), and `ci_CreateColor` (`clientde_impl.cpp`): shogosrc's new form is good for Blood II, the `BLOOD2` block is removed. shogosrc moved the lines above three `BLOOD2` blocks: their `#line` numbers changed. |
| 2026-12-21 | 34ca4ff | 6 files, all in `LITHTECH_MODERN` blocks (M-2, M-3, M-B01; `docs/MODERN.md`). One file added (`regmgrfile.cpp`). `regmgr.cpp` merged by hand. The legacy build does not change. |
| 2026-12-21 | 5247ac3 | 22 files, all in `LITHTECH_MODERN` blocks (M-5 to M-12, M-16, M-17; `docs/MODERN.md`). Seven files added (`d3d_modern.cpp`, `d3d_modern.h`, `m9_horplus.h`, `m16_rawmouse.h`, `m17_gamepad.h`, `m17_padread.h`, `lt_frametime.h`). No conflict. shogosrc moved the lines above the `BLOOD2` blocks of `c_util.cpp` (+27) and `clientde_impl.cpp` (+15): their `#line` numbers changed. `build/build.mk` compiles `d3d_modern.cpp` into `D3D.REN` for the modern build only. The legacy build does not change. |
| 2026-12-21 | dc14518 | 1 file, in a `LITHTECH_MODERN` block (M-B07: the top of the software renderer's window; `docs/MODERN.md`). Blood II's `SOFT.REN` compiles this shared file. No conflict. The legacy build does not change. |
| 2026-12-22 | de33869 | 2 files, all in `LITHTECH_MODERN` blocks (M-19's engine part, shogosrc 46531b3: the mouse wheel from raw input; `docs/MODERN.md`). No conflict. The legacy build does not change. |
| 2026-12-22 | 9866e44 | 10 files, all in `LITHTECH_MODERN` blocks (M-20: the frame rate; M-B09 in shogosrc's form; `docs/MODERN.md`). Two files added (`m20_screenlock.h`, `m20_perf.h`). One conflict: M-B09 of `clientde_impl.cpp`, which blood2src made first (bc6aad2); the file now has shogosrc's form. shogosrc moved the lines above the `BLOOD2` block of `clientde_impl.cpp` (+40): its `#line` number changed (5525 to 5565). The legacy build does not change. |
| 2026-12-22 | 0c280c0 | 1 file added, `src/engine/client/m22_uiscale.h` (M-22: the HUD and the menus scaled to the screen; `docs/MODERN.md`). The engine does not compile it: the client shell includes it (B-11). No conflict. The legacy build does not change. |
| 2026-12-22 | 26a94ca | From bf44481 and 0c280c0 (taken before): 9 files changed, all in `LITHTECH_MODERN` and `LITHTECH_D3D9` blocks (M-21: `d3d9.ren`; M-B10: the clippers' arrays; `docs/MODERN.md`). Six files added (`src/engine/d3d9/`: `ddemu.cpp`, `ddemu.h`, `d9_device.cpp`, `d9.h`, `d3d9.rc`, `d3d9.def`). No conflict. shogosrc's `lmclip.cpp` and `lmworld.cpp` are not in Blood II's `D3D.REN`; the Blood II files of `src/engine-blood2/d3d/` get the same M-B10 guards. `build/build.mk` compiles `d3d9.ren` (`build/mkd3d9.py`) for the modern build only. The legacy build does not change. |
| 2026-12-27 | 184dcf4 | From a1b63c1 (the changes between 26a94ca and it are in Blood II already): M-26, M-28 and M-B22 to M-B92 (`docs/MODERN.md`), all in `LITHTECH_MODERN` blocks. One file added (`src/engine/inc/m28_dpi.h`). Two conflicts: `soundmgr.cpp` (M-B88, a `BLOOD2` block: merged by hand) and `soft/tagnodes.cpp` (M-B68, the same test as B-B19: Blood II's form stays). The fixes in functions that have a Blood II form are made there also. `imamgr.cpp` has more than shogosrc (M-B92). The legacy build does not change. |
| 2026-12-27 | 2fc6db4 | Only `src/engine/lib/IMAMgr/` (`imamgr.h`, `imamgr.cpp`, `imasong.cpp`): the third part of M-B92, a lock (`LITHTECH_MODERN`). The three files are now the same as those of shogosrc. The legacy build does not change. |

The scores after the synchronization to dced115 (2026-12-21), with the
changes of "Tested at the synchronization to dced115" (below):

| Binary | Identical | Near | Unwritten | Unplaced | Identical bytes |
|---|--:|--:|--:|--:|--:|
| `CLIENT.EXE` | 1,848 (was 1,823) | 316 | 23 | 16 | 55.0% (was 51.5%) |
| `SERVER.DLL` | 1,222 (was 1,205) | 148 | 6 | 20 | 64.1% (was 62.8%) |
| `D3D.REN` | 246 (was 245) | 71 | 41 | 13 | 29.6% (was 29.1%) |
| `SOFT.REN` | 219 (was 216) | 66 | 18 | 6 | 22.7% |
| `SOFTSND.DLL` | 42 | 21 | 0 | 11 | 23.5% |
| `IMA.DLL` | 69 (was 67) | 4 | 0 | 0 | 86.2% (was 80.1%) |
| `LAUNCH.DLL` | 28 | 0 | 0 | 0 | 100% |

The synchronization gave 60 functions and lost 12 that were identical
before. All 12 are ties or register choices, not source differences:

| Function | Why it is near now |
|---|---|
| `CClientObjectIO::WriteObject` (Client 0x411d60) | shogosrc calls `DoWriteType` here (Shogo's inline order). In the expanded `CMoArray::Insert`, three addresses have base and index in the other order. |
| `DoesSegmentIntersectBSP` (Client 0x412c90, server 0x10002393) | A declaration-count tie (x87 operand order). No count from 0 to 7 corrects it. |
| `gr_GetPerpendicularVector` (Client 0x428540) | A tie (x87 order). It is identical without shogosrc's new header declarations. |
| `LMessageImpl::ReadFloatFL`, `ReadVectorFL`, `ReadRotationFL`, `WriteWord`, `WriteDWord` (Client 0x433b50, 0x433e10, 0x434050, 0x4344d0, 0x434630) | In the expanded `ReadType` and `WriteType`, `m_Pos` and `m_DataLen` load in the other order, or base and index change places. Ties: other declaration counts change which of them are identical. |
| The out-of-line `GetSpaceLeft` (Client 0x446210, now `CalcSpaceLeft`) | Registers (2 bytes longer). |
| `SMoveAbstract::MoveAttachments` (Client 0x45d660) | A tie (the order of one load and one fadd operand). |
| `w_NodeForIndex` (server 0x10006d0e) | Registers (2 bytes longer). |

Without the inline wrappers of `packet.h` (a test), 10 of the 12 come
back, but 28 functions that the wrappers make identical are lost (for
example 0x449ac0, 3,690 bytes). Thus the wrappers stay. The scoreboard
also has 5 more unplaced functions of ours: four static initializers
(`_$E`) of `s_client.obj`, `game_serialize.obj` and `dprintf.obj` in
`SERVER.DLL`, and `d3d_EnvMapVert` in `D3D.REN` (shogosrc's
`drawmodel.cpp` changed around it). No retail function lost its code.

The scores after the synchronization to 25dcd08 (2026-12-21), with the
changes of "Tested at the synchronization to 25dcd08" (below):

| Binary | Identical | Near | Unwritten | Unplaced | Identical bytes |
|---|--:|--:|--:|--:|--:|
| `CLIENT.EXE` | 1,873 (was 1,848) | 293 | 22 | 13 | 57.7% (was 55.0%) |
| `SERVER.DLL` | 1,241 (was 1,222) | 132 | 6 | 19 | 68.4% (was 64.1%) |
| `D3D.REN` | 246 | 71 | 41 | 13 | 29.6% |
| `SOFT.REN` | 219 | 66 | 18 | 6 | 22.7% |
| `SOFTSND.DLL` | 42 | 21 | 0 | 11 | 23.5% |
| `IMA.DLL` | 69 | 4 | 0 | 0 | 86.2% |
| `LAUNCH.DLL` | 28 | 0 | 0 | 0 | 100% |

No function that was identical is lost. The plain synchronization gave
38 functions and lost 4. Each of the 4 is identical again:

| Function | Cause | Correction |
|---|---|---|
| `fts_ProcessPacket` (Client 0x423c50) | shogosrc a2843da: the `/O1` return-block form | The older form in `ftserv.cpp` (`BLOOD2`, `LT_CLIENT_BUILD`, `#line`) |
| `w_TransformWorldModel` (server 0x10007b5d) | shogosrc 398c6e3: the parentheses around `m_Dist` (x87 order). No declaration count from 0 to 16 corrects it. | The form without parentheses in `de_mainworld.cpp` (`BLOOD2`, `LT_SERVER_BUILD`, `#line`) |
| `sm_TellClientToPreloadStuff` (Client 0x445df0) | A declaration-count tie (two loads in the other order) | `shared/s_client_b2.h`, 6 declarations (3 to 10 work) |
| `si_AnyPointBehind` (server 0x1002379f) | A declaration-count tie (x87 operand order) | `shared/serverde_impl_b2.h`, 2 declarations (2, 3, 10 and 11 work) |

The tie headers also gave `GetSpaceLeft` (Client 0x446210),
`si_AnyPointInFront` (server 0x10023756), and with 36 declarations in
`collision_b2.h`, `DoesSegmentIntersectBSP` (Client 0x412c90, server
0x10002393) and `ReallyClassifyPointsGeneric` (Client 0x412440, server
0x10001d5c).

The 12 functions lost at the synchronization to dced115, tested again:

| Function | Result at 25dcd08 |
|---|---|
| `DoesSegmentIntersectBSP` (Client 0x412c90, server 0x10002393) | Identical with 28 or more declarations in `collision_b2.h`. 33 to 40 also keep `DoesBoxIntersectBSP`: the header has 36. |
| `GetSpaceLeft` (Client 0x446210) | Identical with `s_client_b2.h`. |
| `LMessageImpl::ReadFloatFL`, `ReadVectorFL`, `ReadRotationFL` (Client 0x433b50, 0x433e10, 0x434050) | Identical with 7 to 11 declarations before the includes of `lmessage.cpp`. But then `ReadDWordFL` (0x433aa0) and `ReadStringFL` (0x433c00) are near. Not used: the net gain is 1 function. |
| `LMessageImpl::WriteWord`, `WriteDWord` (Client 0x4344d0, 0x434630) | Near with each count from 0 to 16, 24, 32, 48. |
| `CClientObjectIO::WriteObject` (Client 0x411d60) | Near (the expanded `CMoArray::Insert`). Not tested again. |
| `gr_GetPerpendicularVector` (Client 0x428540) | Near: now 22 bytes longer, not a tie (no count from 0 to 16, 24, 32 or 48 corrects it). |
| `SMoveAbstract::MoveAttachments` (Client 0x45d660) | Near with each count from 0 to 16, 24, 32, 48. |
| `w_NodeForIndex` (server 0x10006d0e) | Near (registers). Not tested again. |

The scores after the synchronization to 619bae6 (2026-12-21), with the
changes of "Tested at the synchronization to 619bae6" (below). The
"was" values are the scores after the update of `ext/tools` (tools
647c777) and before the synchronization:

| Binary | Identical | Near | Unwritten | Unplaced | Identical bytes |
|---|--:|--:|--:|--:|--:|
| `CLIENT.EXE` | 1,881 (was 1,875) | 286 | 17 (was 22) | 11 (was 13) | 58.1% (was 57.7%) |
| `SERVER.DLL` | 1,342 (was 1,242) | 130 | 6 | 9 (was 19) | 70.5% (was 68.4%) |
| `D3D.REN` | 246 | 71 | 41 | 13 | 29.7% |
| `SOFT.REN` | 223 | 62 | 18 | 6 | 22.9% |
| `SOFTSND.DLL` | 42 | 21 | 0 | 11 | 23.6% |
| `IMA.DLL` | 69 | 4 | 0 | 0 | 86.3% |
| `LAUNCH.DLL` | 28 | 0 | 0 | 0 | 100% |

`SERVER.DLL` gets 100 functions because the scoreboard now counts the
code of RezMgr and Lith (0x1003d3b0..0x100406d0, `progress/targets.py`).
`CLIENT.EXE` counts the same code already. 28 rows of the function list
of `CLIENT.EXE` are not functions ("Tested at the synchronization to
619bae6", below): they are not in the counts now.

No function that was identical is lost. The plain synchronization gave
5 functions and lost 7. Each of the 7 is identical again:

| Function | Cause | Correction |
|---|---|---|
| `CSoundMgr::SetListener` (Client 0x463150) | shogosrc d5336bd: the cross product in parts (x87 order) | `VEC_CROSS` in `soundmgr.cpp` (`BLOOD2`, `#line`) |
| `ci_DrawSurfaceSolidColor` (Client 0x40bfe0) | shogosrc 24d83a2: `ci_CreateColor` with three locals and `SETRGB`. No count from 0 to 48 before the includes corrects it. | The older `ci_CreateColor` in `clientde_impl.cpp` (`BLOOD2`, `#line`). `ci_CreateColor` (0x40b9b0) is near with each form. Near again since `ci_GetVarValueFloat` and `ci_GetLightRadius` are in the file: the operands of the `|` in `cis_To16` change their order (156 of 268 bytes, the same behaviour). These changes do not correct it: 0 to 40 declarations before the new functions, 1 to 10 declarations or inline functions at three places near it, 12 operand orders and 7 forms of `cis_To16`, 7 forms of `ci_CreateColor`. |
| `cis_Backup` (Client 0x40de60) | A declaration-count tie (the operands of a multiply) | 5 declarations before `cis_Backup` (`BLOOD2`, `#line`). They keep `ci_SetListener` (0x4086f0) identical. |
| `OnMessageGroupPacket` (Client 0x459440) | A tie (`m_Pos` and `m_DataLen` load in the other order) | `shared/shellnet_b2.h`, 9 declarations (7 to 12 work) |
| `fts_ProcessPacket` (server 0x1000b2f2) | A tie | `shared/ftserv_b2.h`, 8 declarations (5 to 12 work) |
| `OnSoundUpdatePacket` (server 0x1001e98d) | A tie | `shared/s_net_b2.h`, 10 declarations (7 to 14 work) |
| `si_AnyPointBehind` (server 0x1002379f) | The tie moved again | `shared/serverde_impl_b2.h`, now 8 declarations (0, 7, 8, 15 and 16 work) |

The probable cause of the moved ties is the new `GetGuid` of `netmgr.h`
and the new inline `ReadObjectSubPacket` of `shellnet.cpp`. The gains
are `ci_FitPolyGrid` (Client 0x40a8e0), `CClientShell::CreateServerMgr`
(0x410780), `CMoArray<LTRecord>::Init` (0x411900),
`CPacketRef::operator=` (0x45cd70), `CompareSoundInstances` (0x462a70),
and `cm_TagUsedTextures` (0x402190, with its `BLOOD2` block).

The scores after the synchronization to b6bb2d1 (2026-12-21), with the
changes of "Tested at the synchronization to b6bb2d1" (below):

| Binary | Identical | Near | Unwritten | Unplaced | Identical bytes |
|---|--:|--:|--:|--:|--:|
| `CLIENT.EXE` | 1,892 (was 1,881) | 275 | 16 (was 17) | 11 | 59.9% (was 58.1%) |
| `SERVER.DLL` | 1,345 (was 1,342) | 127 | 6 | 9 | 71.0% (was 70.5%) |
| `D3D.REN` | 246 | 71 | 41 | 13 | 29.7% |
| `SOFT.REN` | 223 | 62 | 18 | 6 | 22.9% |
| `SOFTSND.DLL` | 42 | 21 | 0 | 11 | 23.6% |
| `IMA.DLL` | 69 | 4 | 0 | 0 | 86.3% |
| `LAUNCH.DLL` | 28 | 0 | 0 | 0 | 100% |

The plain synchronization gave 13 functions and lost 16. All 16 are
ties of the declaration count. The probable cause is the new inline
`CPacket::GetMsg` of `packet.h`: without it, `w_TransformWorldModel`
is identical again (a test). 15 of the 16 are identical again:

| Function | Correction |
|---|---|
| `cis_Backup` (Client 0x40de60) | 2 declarations before `cis_Backup`, not 5 (1, 2, 9 and 10 work) |
| `sm_TellClientToPreloadStuff` (Client 0x445df0) | `shared/s_client_b2.h`, 2 declarations, not 6 (0 to 4 and 15 to 20 work) |
| `si_AnyPointBehind`, `si_AnyPointInFront` (server 0x1002379f, 0x10023756) | `shared/serverde_impl_b2.h`, 4 declarations, not 8 (only 4 and 5 work) |
| `quat_ConvertFromMatrix`, `ci_EulerRotateX` (Client 0x429970, 0x429ad0) | `shared/impl_common_b2.h`, now also in `Client.dsp`: 12 declarations (12 and 13 work) |
| `PhysicsLT::GetStandingOn`, `gr_GetPerpendicularVector`, `ic_UncompressSuperRotation` (server 0x1000ee88, 0x1000efec, 0x10010095) | `shared/impl_common_b2.h`: 4 declarations, not 11, and 2 declarations before `ic_UncompressSuperRotation` in `impl_common.cpp`. No count before the includes alone gives all three. |
| `LMessageImpl::ReadRawFL`, `ReadObjectFL`, `ReadCompVectorFL`, `ReadCompRotationFL` (Client 0x433d90, 0x433dd0, 0x433fb0, 0x434260) | `shared/lmessage_b2.h` (new), 12 declarations in the Client build |
| `lmsg_AfterRead` (server 0x10012a8e) | `shared/lmessage_b2.h`, 10 declarations in the server build (6 to 13 work) |
| `CPacket::AddPacket` (Client 0x442950) | `shared/packet_b2.h` (new), 10 declarations (7 to 14 work) |

The one loss is `w_TransformWorldModel` (server 0x10007b5d, 338
bytes): 2 bytes longer, the address of the plane in the last dot
product is computed in another way. No count of 0 to 24, 32, 40, 48,
64, 96 or 128 before the includes, no count of 1 to 16 before the
function, shogosrc's parentheses around `m_Dist`, and three other
forms of the last statement (the operands of `VEC_DOT` in the other
order, a `DPlane` pointer, the dot product written out) correct it.
The pointer form is the nearest (338 bytes, 9 instructions different).
`GetMsg` gives `CLTClient::StartHMessageWrite` and
`CLTServer::StartHMessageWrite` (Client 0x406570, 0x44f2e0), thus it
stays.

Three more functions became identical with the new counts:
`ic_GetFileList` (server 0x100108d9; 4 declarations before it in
`impl_common.cpp`), and `w_InitLightTable` and `w_InitLightGrid`
(server 0x1000723c, 0x10007152; `shared/de_mainworld_b2.h`, new, 14
declarations: 11 to 24 and 48 work). `LMessageImpl::ReadByteFL`
(Client 0x433940) was identical after the plain synchronization, but
not with 12 declarations in `lmessage.cpp`. No count makes all seven
functions of the table above and `ReadByteFL` identical.

Without `lmessage_b2.h`, the scoreboard paired the two 63-byte
functions `ReadCompVectorFL` and `ReadCompRotationFL` the wrong way
round: with the other tie, each one has the bytes of the other. The
vtable check of `LMessageImpl` then failed (2 slots). With
`lmessage_b2.h` the pairs are correct again.

The gains of this synchronization (15): `CLTClient::StartHMessageWrite`
(Client 0x406570), `clienthack_InheritModel` (0x4116e0),
`sm_RestoreNextObject` (Client 0x426d60, server 0x1000dedc),
`ic_UncompressRotation` (Client 0x42b1e0, 1,642 bytes),
`OnMessagePacket` of `s_net.cpp` (Client 0x44bf40),
`CLTServer::StartHMessageWrite` (Client 0x44f2e0), `LoadModel`
(0x458b10), `UnpackObjectChange` (0x459a40), `ReadPlaySound`
(0x45a900), `ReadNewSoundInfo` (0x45ae20), `OnMessagePacket` of
`shellnet.cpp` (0x45b780), `w_InitLightGrid` (server 0x10007152),
`w_InitLightTable` (server 0x1000723c) and `ic_GetFileList` (server
0x100108d9).

### Open work after the import

* `LAUNCH.DLL`: the code is complete. The image is not the same: our
  link is not incremental ("`LAUNCH.DLL`", below).
* For a near function that is also in LithTech 3.x (`nolf2src`), try
  the 3.x form first: it is often the 1.x form (shogosrc found this for
  four server functions).
* The compares of six `D3D.REN` functions (`and ah,0x41` in Shogo's
  retail, 0x01 in shogosrc's build) are a difference of the compiler
  version, not of the source (shogosrc). Blood II agrees: its `icl-3.0`
  code tests the flags with `sahf` and a jump, `d3d_LightModel` and
  `d3d_TransformNode` have the same jumps as ours, and
  `d3d_DrawSkyPoly` and `d3d_DrawGouraudPoly` are identical. Keep the
  `<` form.
* `icl` ignores the `-mIPOPT_...` and `-mGLOB_...` options in
  `/Qoption`. `D3DRen.dsp` writes them bare on the `# ADD CPP` line of
  each file (`-mIPOPT_inline_max_total_stats`, `-mGLOB_opt_for_size`),
  and `build/build.mk` gives them to `icl` as they are. Do the same for
  a new file of `src/engine-blood2/d3d/`.
* `d3d_DrawLMTexGroups` (0x1000e2b0, `src/engine-blood2/d3d/lmworld.cpp`)
  is near (registers).

#### Tested at the synchronization to dced115

The import was shogosrc c06bfde. These shogosrc changes came after it.
Each one was tested on Blood II's binaries at the synchronization to
dced115 (2026-12-21):

* 9562dce, `MoveObject` compares with `0.001f`: shogosrc's form is
  Blood II's. The `BLOOD2` define `MO_DELTA_MIN` is removed.
* 1c5c483, the `DLERP` form of `ic_ReadCompPos`: shogosrc has it now.
  The `#ifndef BLOOD2` around the world test stays (Blood II has no
  test). The function stays identical in both binaries.
* a7aa69c, the inline order of `CPacket` (the wrappers `ReadType`,
  `WriteType`, `GetSpaceLeft` of `DoReadType`, `DoWriteType`,
  `CalcSpaceLeft`): `msvc-5.00-7303` agrees for most callers. With
  them, 28 functions are identical that are near without them (for
  example `CLIENT.EXE` 0x449ac0, 3,690 bytes). The new declarations move
  some ties (see "The synchronizations"). `LMessageImpl::WriteByte`
  (0x434380) and `si_SetObjectFilenames` (0x454a60) stay near with and
  without the wrappers. 16b6f83 (`DoReadType` reads through a pointer
  local): without the local, 6 functions are gained and 8 lost. Thus
  the local stays.
* c3f7dff, one `CBaseService`: `CLIENT.EXE` 0x41f700 (the deleting
  destructor) and 0x41f730 were already identical, and they stay
  identical.
* The fold rule of `sm_ConsoleAlloc` and `sm_ConsoleFree`: Blood II's
  `CLIENT.EXE` has no copy of them. Its `sm_InitConsoleCommands`
  (0x449960) gives the console state `operator new` (0x41c720) and
  `operator delete` (0x417bf0) directly. `SERVER.DLL` has the two
  helpers. The Client build now has this form (`BLOOD2` and
  `LT_CLIENT_BUILD`). The operators of shogosrc's `s_client.cpp` make
  0x41c720 and 0x417bf0 identical. In Blood II they are not folded and
  they are in other places (after `de_memory.cpp`, and in
  `consolecommands.cpp` before `con_InitConsoleCommands`): the source
  file of each is not known.
* The `dprintf` caller: no retail function calls `dprintf`. A TRACE in
  RezMgr makes the linker take Lith's `dprintf.obj`, and the linker
  takes the Lith members in the order of the first reference (shogosrc
  dd29834). Blood II's order is `basehash`, `dprintf`, `baselist`,
  `virtlist`: the TRACE of `CRezDir::Load` (a comment in shogosrc)
  gives it. Our `rezmgr.cpp` has this TRACE with `BLOOD2`, and the
  `DPRINTF`, `FILEAPPEND` and `STDOUT` entries of
  `progress/data-known.txt` are gone.
* 676eac1, `CDPrintfFilter::Parse` calls `atol`: Blood II's `SOFTSND.DLL`
  calls `atol` (0x1000dd50) from the two sites in `Parse` too. The
  score of `SOFTSND.DLL` does not change.
* c978002 and 2622c7e (`CIMAMgr::AddSong`, `CIMAMgr::Init`): both are
  identical in `IMA.DLL` too.
* The per-file inline budgets of shogosrc's `d3d.dsp` and `soft.dsp`
  (`drawpsys_tri.cpp`, `drawsky.cpp`, `drawworldmodel.cpp`) are in
  `D3DRen.dsp` and `SoftRen.dsp`.

To tell shogosrc:

* Blood II's form of `src/engine/launch/` ("`LAUNCH.DLL`", below). The
  `LAUNCH_*` names of `launch.h`, the `BLOOD2` blocks, and
  `REGMGR_DELETE_TRUE` in `lithshared/RegMgr/regmgr.cpp` do not change
  Shogo's build. The frame rule of a Debug build
  (`progress/COMPILERS.md`) can help shogosrc's Debug binaries too.
* Blood II's `CLIENT.EXE` confirms that the console state of
  `s_concommand.cpp` and of `consolecommands.cpp` gets the memory
  operators (no fold is necessary in Blood II).
* The `BLOOD2` blocks of `rezmgr.cpp`, `soundinstance.cpp` and
  `s_concommand.cpp` use `#line`: Shogo's build gets the same line
  numbers.

#### Tested at the synchronization to 25dcd08

These shogosrc changes came after dced115. Each one was tested on Blood
II's binaries at the synchronization to 25dcd08 (2026-12-21):

* 3e752e9, the `gethostbyname` message of `tcpdriver.cpp` ends in
  `\n`: shogosrc's form is Blood II's. The `BLOOD2` define
  `TCP_GHBN_NL` is removed. `tcpdriver.cpp` is shogosrc's file. The
  data check of both binaries does not change.
* 72867a4, `sm_CreateNextObject` (a temporary `LTObject` and
  `SObjData`): identical in both Blood II binaries (Client 0x426510,
  server 0x1000d89b).
* a9a23d3, `CServerMgr::Init`: identical in both Blood II binaries
  (Client 0x455330, server 0x10025ee3). Blood II's Client copy needed
  no change of its own.
* eff55be, `w_InitLightTable`: identical in `CLIENT.EXE` (0x41b1a0).
  The `SERVER.DLL` copy (0x1000723c) stays near: 5 bytes shorter, the
  three multiplies of the sizes use other registers.
* 77204a0, the import libraries of `server.dsp` in retail's order:
  Blood II's `SERVER.DLL` imports `WINMM`, `DPLAYX`, `KERNEL32`,
  `USER32`, `ole32`, `WSOCK32` in this order, as Shogo's. `Server.dsp`
  now gives the libraries in this order.
* The `/O1` return-block rule (a2843da, 7ade4e6): Blood II's
  `SERVER.DLL` agrees for `fts_ProcessPacket` (0x1000b2f2, identical
  with the new form). Blood II's `CLIENT.EXE` copy (0x423c50) is
  identical only with the older form: `ftserv.cpp` keeps it for
  `BLOOD2` and `LT_CLIENT_BUILD`. `DStream::ReadString` stays near in
  both binaries (Client 0x421350, server 0x1000a7bc): one store has
  base and index in the other order. In `SERVER.DLL`, no declaration
  count from 0 to 16, 24, 32, 40 or 48 corrects it.
* 119fb80, `DoInterObjectCollisionResponse`: near in both Blood II
  binaries. In `SERVER.DLL` (0x10003c19) it is a tie: 28 declarations
  before the includes of `collision.cpp` make it identical, but then
  `DoesBoxIntersectBSP` is near in both binaries. The `CLIENT.EXE`
  copy (0x414cb0) is 2 bytes shorter (x87 order).
* c57d0c2, `tcp_BuildSockaddrFromString` (server 0x10029943): near, 2
  bytes longer (other registers in the loop). 4230b0c,
  `TCPDriver::GetTcpIpAddress` (server 0x1002ad69): near, one load has
  base and index in the other order. No declaration count from 0 to
  16, 24, 32, 40 or 48 corrects either.
* 9220c76, `si_SetObjectFilenames`: near in both Blood II binaries.
  Server (0x1002580f): the same size, `ebx` and `edi` change places.
  Client (0x454a60): 4 bytes shorter, one local stays in a register.
* The two constants of 1/255: retail `SERVER.DLL` has two copies of
  the float 1/255, and `CLIENT.EXE` has four. Our images have the same
  counts. The float-constant check (`ext/tools/fpconst.py`) finds no
  difference.
* 398c6e3, the parentheses around `m_Dist` in `w_TransformWorldModel`:
  Blood II's `CLIENT.EXE` copy (0x41c100) stays near. The `SERVER.DLL`
  copy (0x10007b5d) is identical only without them: `de_mainworld.cpp`
  keeps that form for `BLOOD2` and `LT_SERVER_BUILD`.
* f90c051 (`vis_DefaultLeafFn`) and the new inline `SetMainDriver` of
  `netmgr.h`: new declarations in shared headers. At this
  synchronization the ties of `sm_TellClientToPreloadStuff` and
  `si_AnyPointBehind` moved ("The synchronizations", above). These
  declarations, or the changes in the two source files, can be the
  cause.
* 88fb036, 200d6fc, 879b5ed (`SOFT.REN`): `SoftRen.dsp` has the new
  inline budget of `rast_draw.cpp` (1900). The score of `SOFT.REN` does
  not change (219 identical).

`make test` passes (both games reach a level, both dedicated servers
host). `build/playtest.sh` with `build/playtest-newgame.txt` starts a
new game from the menu: the first level of Blood II draws.

Found at this synchronization:

* The build did not compile a file again when only its `/FI` header
  changed: `ext/tools/mkdeps.py` did not see the header as a
  dependency. Corrected after this synchronization (tools 647c777).

To tell shogosrc:

* Blood II's `CLIENT.EXE` has the older form of `fts_ProcessPacket`,
  and Blood II's `SERVER.DLL` has `w_TransformWorldModel` without the
  parentheses around `m_Dist`. Both forms are in `BLOOD2` blocks; they
  do not change Shogo's build.
* `sm_CreateNextObject`, `CServerMgr::Init` (both binaries) and
  `w_InitLightTable` (Client) are identical in Blood II too: the forms
  are confirmed by a second game.
* Blood II's `SERVER.DLL` has Shogo's import order.

#### Tested at the synchronization to 619bae6

These shogosrc changes came after 25dcd08. Each one was tested on Blood
II's binaries at the synchronization to 619bae6 (2026-12-21):

* 910d82c, the zero initializers of `render.cpp` (the retail order of
  `.bss`): `cm_TagUsedTextures` (Client 0x402190) is not identical with
  them in Blood II. It is identical only when the loop of the global
  pans uses the unsigned `i` (`jb`, not `jl`): `c_util.cpp` has this
  form for `BLOOD2`. The data check of `CLIENT.EXE` does not change.
* 08c4d19, `CompareSoundInstances`: identical in Blood II's
  `CLIENT.EXE` (0x462a70). shogosrc gives it as 1 byte different for
  Shogo.
* d5336bd, `CSoundMgr::SetListener` with the cross product in parts:
  Blood II's copy (0x463150) is identical only with `VEC_CROSS`.
  `soundmgr.cpp` keeps that form for `BLOOD2`.
* a4ac88d, `CSoundMgr::PlaySound`: near in Blood II (0x462bd0, 544
  bytes against 526). Our copy has two more return blocks.
* a92ebac, `CClientMgr::SendUpdate`: near in Blood II (0x401600, 569
  bytes against 541).
* 870667c, `CClientShell::CreateServerMgr` (the 3.x `GetAppGuid` form):
  identical in Blood II (0x410780).
* 97dcc50 and 24d83a2, the inline `ReadObjectSubPacket` of
  `shellnet.cpp`, the new `GetGuid` of `netmgr.h`, and the new
  `ci_CreateColor`: these moved four ties and changed
  `ci_DrawSurfaceSolidColor` ("The synchronizations", above).
* 6101a78 and the other NEAR notes: comments only. They change no line
  number.
* a39b47a, the library order of the link lines. The import directories
  and the order of the library code in `.text` of the retail images
  were compared:
  * `CLIENT.EXE` imports `MSS32`, `WINMM`, `DPLAYX`, `DINPUT`,
    `KERNEL32`, `USER32`, `GDI32`, `OLE32`, `WSOCK32` in this order, as
    Shogo's. `Client.dsp` now names Miles' import libraries first and
    the system libraries in this order. Then 160 of 221 IAT slots are
    different (214 before). Blood II's code has the runtime after Lith
    (`malloc.obj` at 0x46c340), so `Client.dsp` does not name
    `libcmt.lib`. With shogosrc's `StdLith libcmt Lith RezMgr`, 138 slots
    are different, but the runtime comes before RezMgr.
  * In `SERVER.DLL`, the runtime follows StdLith (from 0x1002c280) and
    comes before RezMgr (0x1003d3b0), as with shogosrc's order.
    `Server.dsp` now names `StdLith libcmt Lith RezMgr`. Then 2 of 113
    IAT slots are different (49 before): `GetTempFileNameA` and
    `GetTempPathA` change places.
  * No identical function changes. One false pairing goes: the import
    thunk of `DPLAYX` at `SERVER.DLL` 0x1002bc5c was "near" to
    `vis_DefaultFilter` and is now "todo".
* 7ed986c, the rows from the locale tables of the C runtime: Blood II's
  `CLIENT.EXE` has the same 28 rows (the address is the text, so the
  addresses are Shogo's). The text is in `.data` at
  0x48e27c..0x48e93c. No call, jump or other reference goes to the
  addresses. `progress/CLIENT-screen-exclude.csv` gives each row with
  the function that holds it.

`make test` passes (both games reach a level, both dedicated servers
host). `build/playtest.sh` with `build/playtest-newgame.txt` starts a
new game from the menu: the first level of Blood II draws.

Found at this synchronization:

* 11 more rows of the function list of `CLIENT.EXE` come from the ends
  of strings in `.data`, not from the locale tables. For example,
  0x444553 is "SED" of "WSAECONNREFUSED", and 0x46544e is "NTF" of
  "DPRINTF". The other 9 are 0x444554, 0x444955, 0x444c52, 0x444e45,
  0x444e55, 0x45444f, 0x454c49, 0x455a49 and 0x474e4f. They are not
  in `progress/CLIENT-screen-exclude.csv` yet.
* An `/FI` header with no declarations moves the declaration count by
  one (`src/engine-blood2/README.md`).
* Each build makes `Blood2.ico`, `LTGUIMgr.lib` and `BareList.lib`
  again and links the game DLLs again, also when no source changed.

To tell shogosrc:

* Blood II's `CLIENT.EXE` has `VEC_CROSS` in `CSoundMgr::SetListener`
  and the older `ci_CreateColor`. Both forms are in `BLOOD2` blocks.
* `CompareSoundInstances` is identical in Blood II.
* `cm_TagUsedTextures` in Blood II uses an unsigned index for the
  global pans. Shogo's 1-byte difference can have the same cause.
* The 28 locale rows are the same in both games. The 11 string-end
  rows above can be in Shogo's function list too.
* Blood II's `SERVER.DLL` agrees with `StdLith libcmt Lith RezMgr`.
  Blood II's `CLIENT.EXE` has the runtime after Lith.

#### Tested at the synchronization to b6bb2d1

These shogosrc changes came after 619bae6 (the work of cs-near-7,
srv-near-4 and srv-near-5). Each one was tested on Blood
II's binaries at the synchronization to b6bb2d1 (2026-12-21):

* df84cf2 and 32a87a6, `OnMessagePacket` with NOLF's
  `ReadByteFromEnd` form: identical in Blood II, both copies of
  `CLIENT.EXE` (`shellnet.cpp` 0x45b780, `s_net.cpp` 0x44bf40).
* f61aecf, `ci_CreateColor` with the three ftol results in an array:
  `ci_DrawSurfaceSolidColor` (Client 0x40bfe0) stays identical with
  it. The `BLOOD2` block with the form before 24d83a2 is removed.
  `ci_CreateColor` itself (0x40b9b0) stays near: 6 instructions, the
  shift is on `esi` in retail and on `eax` in ours.
* f06ddb9 and d7a421a, `LoadModel` with the first insert written out,
  and `clienthack_InheritModel`: identical in Blood II (0x458b10,
  0x4116e0).
* acd50f2, `w_DoLightLookup` with the cell indexes in an array: near
  in both binaries (Client 0x405650: 1,288 bytes against 1,276; server
  0x1002121d: 919 against 906).
* `w_InitLightTable` of `SERVER.DLL` (0x1000723c), near at 619bae6 (the
  multiplies of the sizes in other registers): identical with 11 to 24
  or 48 declarations before the includes of `de_mainworld.cpp`
  (`shared/de_mainworld_b2.h`). Thus it was a tie.
* 6ca25fa, `sav_RestoreObjects`: near in both Blood II binaries.
  Server (0x1000d4b2): 1,000 bytes against 1,001, one block (retail
  loads the first object into a register before the push). Client
  (0x426080): 1,144 bytes against 1,153.
* dc44511, `sm_RestoreNextObject`: identical in both Blood II binaries
  (Client 0x426d60, server 0x1000dedc).
* 57b322f, `CollideBoxWithTree` with the `vPush` local: near in both
  Blood II binaries (server 0x10002ee8: 1,155 bytes against 1,161;
  Client 0x413c00: 2,263 against 2,296).
* 6af73eb, `StairStep` with `VEC_DOT` of the plane normal in place of
  `DIST_TO_PLANE`: near in both (Client 0x414780, server 0x100037b0).
  `DoInterObjectCollisionResponse` (server 0x10003c19) stays near (6
  instructions, the x87 operand order); `DoesSegmentIntersectBSP` and
  `DoesBoxIntersectBSP` stay identical in both binaries with
  `collision_b2.h`.
* 567ef0d and 29a4747, `UnpackObjectChange`, `ReadPlaySound`,
  `ReadNewSoundInfo`: identical in Blood II (0x459a40, 0x45a900,
  0x45ae20).
* 001f9d4 and c2b92f6, `StartHMessageWrite` with the inline
  `CPacket::GetMsg`: identical in Blood II (`CLTClient` 0x406570,
  `CLTServer` 0x44f2e0). The new inline function of `packet.h` moved
  16 ties ("The synchronizations", above).
* 4f3406d, `ic_ReadCompPos` with the three values in an array: stays
  identical in both binaries (Client 0x42a6c0, server 0x1000fea7).
* c842134, `ic_GetFileList` with NOLF's `nType`: identical in
  `SERVER.DLL` (0x100108d9) with 4 declarations before it. Near in
  `CLIENT.EXE` (0x42c0d0).
* 7baffb7, `sm_SetObjectSpecialEffectMessage`: near in both Blood II
  binaries (Client 0x44ce50, server 0x1001f79d).
* 9073be2, 608fa9b, edbe740, 0154692, d21eda0 (`RelightWorld`,
  `OnLightGridPacket`, `CSoundMgr::Update`, `cf_CopyText`,
  `sm_SaveObjectData`): near in `CLIENT.EXE` (0x45c0d0, 0x45be40,
  0x4621a0, 0x467630, 0x425a20). `sm_SaveObjectData` stays identical
  in `SERVER.DLL` (0x1000ced6).
* The NEAR notes and comments of the other commits change no code.
* Our `BLOOD2` forms, tested again with shogosrc's forms in their
  place: `CSoundMgr::SetListener` (Client 0x463150),
  `cm_TagUsedTextures` (0x402190), `fts_ProcessPacket` (Client
  0x423c50) are near with shogosrc's forms. The `BLOOD2` blocks stay.
  `w_TransformWorldModel` (server 0x10007b5d) is near with both forms
  ("The synchronizations", above). The `BLOOD2` block stays, because
  it was the form that was identical.
* The tie headers: `collision_b2.h`, `de_objects_b2.h`,
  `shellnet_b2.h`, `ftserv_b2.h` and `s_net_b2.h` keep their counts.
  The counts of `s_client_b2.h`, `serverde_impl_b2.h`,
  `impl_common_b2.h` and of the declarations before `cis_Backup`
  changed; `lmessage_b2.h`, `packet_b2.h` and `de_mainworld_b2.h` are
  new.

Found at this synchronization:

* The names of the unused declarations are part of the tie. In
  `impl_common.cpp`, 4 declarations before `ic_GetFileList` with the
  names `blood2src_mid0` to `blood2src_mid3` (the names of the block
  before `ic_UncompressSuperRotation`, repeated) make it identical; 4
  declarations with the names `blood2src_mid2` to `blood2src_mid5` do
  not.
* `lmessage.cpp` has two 63-byte functions, `ReadCompVectorFL` and
  `ReadCompRotationFL`, that are the same except for the function that
  they call. When the tie gives each one the bytes of the other, the
  scoreboard pairs them the wrong way round, and the vtable check
  fails. The scoreboard can look at the call target before it pairs
  two functions of the same size (`ext/tools/progress.py`).
* Two compiles in one Wine prefix at the same time can fail with
  "Cannot open compiler intermediate file" or C1001: they use the same
  temporary files.

To tell shogosrc:

* The inline `CPacket::GetMsg` of `packet.h` moved 16 ties of Blood II
  (`CLIENT.EXE` and `SERVER.DLL`). Blood II now has tie headers for
  `lmessage.cpp`, `packet.cpp` and `de_mainworld.cpp` too. It can be
  useful to look at Shogo's functions of these files again.
* `w_TransformWorldModel` (Blood II `SERVER.DLL` 0x10007b5d) is near
  since `GetMsg`, with and without the parentheses around `m_Dist`.
  A `DPlane` pointer for the last dot product gives 338 bytes (the
  retail size) with 9 instructions different.
* `OnMessagePacket` (both copies), `LoadModel`,
  `clienthack_InheritModel`, `sm_RestoreNextObject` (both binaries),
  `UnpackObjectChange`, `ReadPlaySound`, `ReadNewSoundInfo`,
  `StartHMessageWrite` (both classes), `ic_ReadCompPos` and
  `ic_GetFileList` (server) are identical in Blood II too.
* shogosrc's `ci_CreateColor` also gives Blood II's
  `ci_DrawSurfaceSolidColor`. Blood II has no `BLOOD2` block for it
  now.
* `w_InitLightTable` (server) is a tie in Blood II: a declaration count
  makes it identical.

### `LAUNCH.DLL`

Retail `LAUNCH.DLL` (1998-09-13) is a VC5 Debug build (`/MTd /Od /Z7`)
with an incremental link. Blood II's source is an older form of
shogosrc's `src/engine/launch/` ("The Blood II changes found", above).
All 28 functions are identical (2026-12-21). The game ships our
`LAUNCH.DLL`.

Blood II adds one function, 0x100011ae. It finds a CD-ROM drive: the
drive in the registry, then the drive of the current directory
(`GetCurrentDirectoryA`), then the first CD-ROM drive from A to Z. No
code calls it and it has no export. We call it `FindCdRomDrive`.

`CLIENT.EXE` loads `launch.dll` only with `-launch`
(`src/engine/client/client.cpp`). `BLOOD2.EXE` does not load it: the
launcher gives the command line itself. A test program
(`GetLithTechCommandLine` with `CLIENT.EXE -launch`, under Wine, in the
retail game directory) gets the same 14 arguments from retail and from
ours. With the settings "Disable Sound", "Disable Fog", "Save Commands"
and "Commands" in the registry, it gets the same 21 arguments.

The image is not the same as retail, for these reasons. They are not
in the source:

* Retail is an incremental link: a table of 14 `jmp` thunks at
  0x10001005, and `int3` padding after each object. Link 5.10 cannot
  write a map of an incremental link. With `/map` it links
  non-incrementally (LNK4073). Without `/map`, and with
  `/incremental:yes`, link 5.10 under Wine also gives LNK4073. Thus
  ours is not incremental, and every address is different.
* The scoreboard (`progress/targets.py`) scores the objects' code
  (0x100010a0..0x10002718) and the `regmgr` library
  (0x10002740..0x10002d00). The table of jumps, the linker's import
  thunks (0x10002718) and `libcmtd.lib` (from `strcpy`, 0x10002d00) are
  outside these ranges.
* Retail calls nine functions through the table of jumps.
  `ext/tools/vtabcheck.py` does not follow a `jmp`, thus
  `progress/vtab-known.txt` lists the nine callees. Each `jmp` goes to
  the function that our call reaches (we examined the table, 2026-12-21).
  For the tools: `vtabcheck.py` can follow a `jmp rel32` at the target
  of a call when the direct compare fails. Then the list is not
  necessary.

## Structures

The object banks of `om_Init` (`objectmgr.cpp`) give the sizes of the
object structures. They are the same in Blood II and Shogo:

| Structure | Size |
|---|--:|
| `LTObject` | 0x128 |
| `ModelInstance` | 0x180 |
| `WorldModelInstance` | 0x1ac |
| `SpriteInstance` | 0x148 |
| `DynamicLight` | 0x12c |
| `CameraInstance` | 0x150 |
| `LTParticleSystem` | 0x1c8 |
| `LTPolyGrid` | 0x1178 |
| `LineSystem` | 0x19c |
| `ContainerInstance` | 0x1b0 |
| `PSParticle` | 0x30 |
| `LSLine` | 0x44 |
| `Attachment` | 0x28 |
| `CPacket` (`new` in `packet_Get`, 0x44275b) | 0x5c |

`CPacket` has its `m_Data` array at +0x50 in the two games.

The method to find offset changes:

1. Compare each b function with its Shogo partner, instruction by
   instruction, and collect the pairs of different offsets. Many pairs
   (for example `CPacket` +0x38 and +0x36 in 17 functions) come from a
   different order of instructions: the VC5 code reads the two members
   in the opposite order. These pairs are not structure changes.
2. Compare each b function with the `msvc-5.00-7303` object of
   shogosrc's source (the same compiler). Of 138 such `CLIENT.EXE`
   functions, only 7 are different in offsets only; of 83 `SERVER.DLL`
   functions, 8. The pairs do not repeat across functions.

The SDK headers (`AppHeaders`) of Blood II are the same as Shogo's
version 2.2, except `generic_msg_de.h` and the extra `SpriteControl.h`.
Thus the interfaces `ClientDE` and `ServerDE` are the same.

Candidates to examine during the work on each file:

| Where | Shogo | Blood II | Possible meaning |
|---|---|---|---|
| `OnUnguaranteedUpdatePacket` (0x45b410) | `test $0x20,%bh` | `test $0x80,%bh` | A different update flag bit. |
| `input_SetupDeviceFormats` (0x42d9b0) | stack 0xbfc | stack 0xc00 | A larger local buffer. |
| `ic_GetModelNodeTransform` (0x428a40) | stack 0xa4 | stack 0xa8 | One more local. |
| `ic_SetupEuler` (0x429290) | stack 0x5c | stack 0x58 | One less local. |
| `si_GetPropGeneric` (0x451330) | +0x58, +0x5c | +0x5c, +0x60 | `GenericProp` has one more member before +0x58. |
| `LocalDriver::GetPacket` (0x435a90) | +0x58, +0x3c | +0x14, +0x98 | Not a structure change: Blood II calls `CMoArray<DBYTE>::GetArray` (0x435dd0), so the unoptimized code loads the members in another order. Identical with `src/engine-blood2/shared/localdriver_b2.cpp`. |

## Proposed packages

The engine source comes from shogosrc, in one import (`docs/PLAN.md`,
package 5). This split follows shogosrc's `SPLIT.md`: one package for
each group of source files.

### Before the import

These packages do not need shogosrc's code. Write them in
`out/scratch/engine/` or in a branch, then add them after the import.

| Package | Files | Bytes | Note |
|---|---|--:|---|
| engine-client-new | The c functions of `CLIENT.EXE` (the table above) | 0 | Done (2026-12-20). No new code: all c rows are Shogo functions. The package gave four fragments for shogosrc's files (`src/engine-blood2/`). |
| engine-d3d-new | D3D-N1 to D3D-N5, and the c runs of `D3D.REN` | 86,219 (about 51 KB truly new) | `icl-3.0` `/O1` `/Qip`. The largest part of new code. Done for the large rows (2026-12-21): 6 files in the build, 17 functions identical and 1 near (`d3d_DrawLMTexGroups`); see "The Blood II files of `D3D.REN`". |
| engine-softsnd | `softsnd.cpp` changes | 5,400 | Small; shogosrc has the file. |

### After the import

These packages change shogosrc's files. Start each one when its files
are in shogosrc and the import is done. The order is by the bytes to
change (class b).

| Package | Files | b bytes |
|---|---|--:|
| engine-client-move | `CLIENT.EXE`: `moveobject.cpp`, `collision.cpp` | 28,932 |
| engine-client-net | `CLIENT.EXE`: `shellnet.cpp`, `s_net.cpp`, `s_client.cpp`, `netmgr.cpp`, `servermgr.cpp`, `dplaydriver.cpp`, `tcpdriver.cpp`, `game_serialize.cpp` | 57,744 |
| engine-client-impl | `CLIENT.EXE`: `clientde_impl.cpp`, `serverde_impl.cpp`, `impl_common.cpp`, `interface_helpers.cpp`, `client.cpp`, `clientmgr.cpp` | 32,219 |
| engine-client-world | `CLIENT.EXE`: `de_mainworld.cpp`, `model.cpp`, `input.cpp` | 20,427 |
| engine-client-sound | `CLIENT.EXE`: `soundmgr.cpp`, `soundinstance.cpp`, `soundbuffer.cpp` | 13,440 |
| engine-server | `SERVER.DLL`: all b files (`moveobject.cpp`, `collision.cpp`, `servermgr.cpp` and others) | 63,934 |
| engine-d3d-changed | `D3D.REN`: all b files (`drawworldmodel.cpp`, `drawmodel_tri.cpp`, `drawmodelshadows.cpp`, `d3d_texture.cpp`, `common_draw.cpp`, `drawpolygrid.cpp`, `drawmodel.cpp` and others) | 164,651 |

`SERVER.DLL` and `CLIENT.EXE` use the same source files (the shared
engine): do the server changes and the client changes of one file in
the same package.

## Open questions

* The names of the D3D-N blocks. The 2.0 and 1.0 engines of Blood II
  (`docs/PLAN.md`) can show which blocks are older.
* The b functions with a partner that is not identical in shogosrc yet
  (about 320,000 bytes over the four binaries). Do the a2 test again
  after shogosrc writes them.
