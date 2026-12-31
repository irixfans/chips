# What the SN2 PROMs do for Itanium family 0x20 (Montecito, Montvale)

Question. What do the snprom 10.54 images carry for processors with `cpuid[3]` family `0x20`, and where do they branch on family or model?

Images: `shub1snprom.bin` (SAL 5.04, sha256 `51ccf9ad...`, mapped at `0xffa00000`) and `shub2snprom.bin` (SAL 1.54, sha256 `3ea83318...`, mapped at `0xff400000`), sizes and full hashes in [references/irix-files.md](../../../references/irix-files.md#sn2-firmware-and-kernels). Read in flat `ia64-linux-gnu-objdump` listings and from the image bytes. Nothing ran. "Montecito" (model 0) and "Montvale" (model 1) are the usual names for the `cpuid[3]` models; the images print neither, so the names are inferred.

## In brief

| | SHub 1 image | SHub 2 image | Rating |
|---|---|---|---|
| Rows for family `0x20` in the first (PAL version) table | none | models 0 and 1 | established |
| Records for family `0x20` in the second (stepping) table | 8 | 8 | established |
| Family `0x20` PAL_A and PAL_B images | none | a pair for model 0 and a pair for model 1 | established |
| OS halt calls on model 0 | reach PAL_B | reach PAL_B | established |
| OS halt calls on model 1 (and every other CPU) | return success, no halt | the same | established |

So the SHub 1 image carries stepping data and code paths for family `0x20` but no PAL that could start one (no FIT match for the generic PAL_A; that it cannot boot a Montecito is inferred).

## The `cpuid[3]` tables

The full SHub 2 record layout, the match rules and what each field drives are in [the SHub 2 CPU lookup page](../../../devices/shub/shub2-cpu-lookup.md). This section adds the SHub 1 side.

**Addresses (established).**

| | SHub 1 SAL_A / SAL_B copy | SHub 2 SAL_A / SAL_B copy |
|---|---|---|
| First table: masked key, PAL_A version, PAL_B version | `0xffc51648` (`0x48` bytes) / `0xffc2bf10` | `0xff6768f0` (`0x60` bytes) / `0xff6516c0` |
| Second table: full `cpuid[3]`, `0x60`-byte records | `0xffc51000` / `0xffbe0a10` | `0xff6762a8` / `0xff6018a8` |
| SAL_A search code | `cpuid[3]` reads at `0xffc4eaa6`, `0xffc4eb66` | `0xff674856`, `0xff674916` |
| SAL_B search code | `0xffaeb5c6`, `0xffaeb686` | `0xff500156`, `0xff500216` |

Each SAL_B copy is byte-identical to its SAL_A table (established, compared).

**First table (established).** The key is `cpuid[3] & 0xffffff0000` (architecture revision, family, model). SHub 1: `0x1f000000` to PAL 7.31/7.79, `0x1f010000` to 5.37/5.73, `0x1f020000` to 1.27/2.25. SHub 2: `0x1f010000` to 5.37/5.73, `0x1f020000` to 1.27/2.25, `0x20000000` to 7.46/9.68, `0x20010000` to 1.08/1.14.

**Family `0x20` records (established; the same keys and values in both images).** The key is the whole `cpuid[3]`; the last byte pair below is model and revision.

| `cpuid[3]` | Name in the record | PAL version window (A and B) | CPU test words, early / late |
|---|---|---|---|
| `0x20000104` | A1 | 1.10 to 9.99 | `0x51` / `0x10000051` |
| `0x20000204` | B0 | 2.11 to 9.99 | `0x51` / `0x10000051` |
| `0x20000304` | B1 | 3.04 to 9.99 | `0x51` / `0x10000051` |
| `0x20000404` | C0 | 3.04 to 9.99 | `0x51` / `0x10000051` |
| `0x20000504` | C1 | 7.10 to 9.99 | `0x51` / `0x51` |
| `0x20000704` | C2 | 7.10 to 9.99 | `0x51` / `0x51` |
| `0x20010004` | A0 | 0.00 to 99.99 | `0x51` / `0x51` |
| `0x20010104` | A1 | 0.00 to 99.99 | `0x51` / `0x51` |

What a row selects (established unless noted):
- **PAL image: nothing.** In SAL_A the only output is an OR of `+0x40 >> 16` into `r37`, which is zero in every record. The image is picked by PAL from the FIT, below.
- **SAL behaviour.** SAL_B uses the record for processor feature sets, bus features, CPU self-test words and the printed stepping name. The record layout is the one on the SHub 2 page; its consumers were read in the SHub 2 image only, so that they match in SHub 1 is inferred.
- **Clock and cache tables: none keyed on `cpuid[3]`** was found among the `cpuid[3]` sites below. The one cache-size effect is the `CacheSize` variable.

## PAL images and how one is chosen

**SHub 2 (established).** FIT entries of type `0x0e` (processor-specific PAL_A) and `0x01` (PAL_B) for family `0x20`:

| Image | FIT version | File offset | Size | Header dword |
|---|---|---|---|---|
| PAL_A, model 0 | 7.46 | `0x6d7540` | `0xb310` | `+0x14` = `0x20000746` |
| PAL_B, model 0 | 9.68 | `0x538000` | `0xc5df0` | `+0x10114` = `0x20000968` |
| PAL_A, model 1 | 1.08 | `0x6e2850` | `0xc060` | `+0x14` = `0x20010108` |
| PAL_B, model 1 | 1.14 | `0x600000` | `0xca0a0` | `+0x10114` = `0x20010114` |

**SHub 1 (established).** Its FIT lists PAL_A 7.31, 5.37, 1.27 and PAL_B 7.79, 5.73, 2.25, all family `0x1f`. None of the four header dwords above occurs at any 4-byte offset of the file, while the same search finds them in the SHub 2 file, so no family `0x20` PAL sits outside the FIT under an unchanged header. The alternate FIT pointer at `0xffffffc8` is zero in both images.

**Selection (established for the FIT walk).** The FIT type and version fields do not name a processor: the family and model are in the image's header dword (bytes, low to high: PAL version minor, major, model, family), and the FIT version is the PAL version. The [generic PAL_A](boot-sequence.md#the-generic-pal_a-search-and-the-hand-off-established), byte-identical in the two images, walks type `0x0e` entries, requires family and model to equal `cpuid[3]`'s and takes the highest revision. Its machine-check and INIT hand-off matches PAL_B the same way on `+0x10114`. How PAL_A 7.46 and 1.08 pick PAL_B at boot was not read (that they use `+0x10114` too is inferred).

## The PAL_PROC shim: model 0 against model 1

The routine SAL copies to `0x1fff800` and publishes as PAL_PROC (SHub 1 `0xffb12750`, file `0x112750`; SHub 2 `0xff5354d0`, file `0x1354d0`) is read in [pal-instructions.md](pal-instructions.md#pal_halt_light-entry-checks-an-os-call-pal_b-573-sal-504). Confirmed for both images (established):

1. It compares `r32` with 28 (PAL_HALT), 29 (PAL_HALT_LIGHT) and 522.
2. It reads `cpuid[3]` once (`0xffb12770`, `0xff5354f0`), extracts bits 39:16 (`extr.u r17=r17,16,24`) and compares with `0x2000`.
3. A listed index with any other value returns through `b0` with `r8` to `r11` zero.

There is one compare and no mask or second value. **Model 1 gives `0x2001`, does not match, and takes the no-halt return** for all three indexes, although the SHub 2 image carries a model 1 PAL (established for the code; what that costs on hardware was not measured). The two copies differ in the `cr.lid` field width used to find the per-CPU PAL entry (4 bits on SHub 1, 3 on SHub 2).

Linux's static PAL wrapper keeps the index in `r32` through the branch (`ia64_pal_call_static` in `arch/ia64/kernel/pal.S`, linux-sn2 `69571599c577`), so the test applies to the kernel's idle halt (established).

**Index 522** has no name in that tree's `asm/pal.h`, and it lies in the implementation-specific static range. In the Itanium 2 PAL_B 5.73 it is a variant of the PAL_HALT_LIGHT routine with a different `msr[1553]` value ([the halt section](pal-instructions.md#7-pal_halt_light-and-pal_halt-pal_b-573)). Its name and its meaning to a caller are **unknown**; a search of the Library found none, and processor-specific PAL documentation would settle it. Whether PAL_B 9.68 and 1.14 implement it was not read.

## Every `cpuid[3]` branch on family or model

Method: every `mov rN=cpuid[3]` in SAL_A, SAL_B, the SAL runtime, the EFI image, the two other expanded components (`0x13`, `0x22` drivers), found by listing all `cpuid` reads and keeping index 3. PAL_A and PAL_B are excluded. A read whose index register was set more than 40 instructions earlier would show as unresolved; the one such hit is data. The runtime, EFI, `0x13` and driver components read no `cpuid[3]`.

| Site | SHub 1 | SHub 2 | Family `0x20` effect | Rating |
|---|---|---|---|---|
| Table searches | SAL_A and SAL_B above | above | row and record as above | established |
| PAL_PROC shim | `0xffb12770` | `0xff5354f0` | model 0 only reaches PAL_B for 28, 29, 522 | established |
| Copy to per-processor memory in the switch-to-RAM path | `0xffac6bf0` | `0xff4d4460` | family compare (bits 31:24, both models): branches over the block, to `0xffac7380` / `0xff4d4fe0` | established for the branch; that the two targets do the same work is inferred |
| `CacheSize` NVRAM variable | `0xffaebfa0`, `0xffaec0c0` | `0xff500a40`, `0xff500b60` | the two routines return at once unless the family is `0x20`; with it they read `CacheSize` (the image's warning string is "cache size of %d Mb not resized to %d Mb") | established for the compare; the resize is inferred from the string |
| Version report | `0xffb20cf0` | `0xff5454f0` | no branch: the value is passed to a print | inferred |

**Cores and threads.** No `cpuid[3]` test decides them. SAL_B asks PAL_LOGICAL_TO_PHYSICAL (42) and treats a status of -1 as one core with one thread ([smp-and-timers.md](smp-and-timers.md#slave-threads-wake-and-park-established) for SHub 1, [the SHub 2 page](../../../devices/shub/shub2-cpu-lookup.md#3-madison-9m-against-montecito) for SHub 2). The shim passes 42 to PAL_B on every processor, so Linux gets the counts from PAL. It also calls SAL PHYSICAL_ID_INFO, whose SHub 1 handler does not write `r9` ([runtime services](sal/runtime-services.md), **unknown** what it leaves there).

## PAL_A authentication and the reset vector

Question. A model that checks the Madison DSA tail at the generic PAL_A's `br.ia` (`r5` = 1) rejects PAL_A 7.46 and 1.08, so the SHub 2 PROM stops before any console output. What does the call check on family `0x20`, and is the reset vector Madison's?

**The call (established, read in the code).** The generic PAL_A does not branch on family here. It passes `r2` = image address with bit 63, `r3` = size in 16-byte units, `r5` = 1 and `b0` = `0xffff8730` (`0xffff86e0` to `0xffff872c`). On return `r1` = 0 accepts and any other value goes on to the next FIT entry (`0xffff8732`). An accepted image is entered at image offset `0x300`. All four family `0x20` and Madison PAL_A FIT entries have bit 24 of the second word clear, so none takes the software verifier, and all four pass the FIT checksum.

**The tail.** Offsets are from the image start; N is the image length.

| Fact | Rating |
|---|---|
| PAL_A 7.46 (file `0x6d7540`, N = `0xb310`) and 1.08 (`0x6e2850`, N = `0xc060`) start with 16 zero bytes and end in 256 high-entropy bytes (file `0x6e2750` and `0x6ee7b0`), after a bundle that is the same in both | established |
| Those 256 bytes are a 2048-bit signature | inferred (size and position only) |
| PAL_B 9.68 and 1.14 end in 512 high-entropy bytes. The first 256 of 9.68's have small factors in either byte order, so they are not an RSA modulus | established |
| Scheme, hashed byte range and key | unknown |

**What was tried (established as negative results).**
- The [Madison rule](pal-authentication.md) does not verify either image.
- No RSA key for the tails was found in `shub2snprom.bin`. Every 4-byte-aligned 256-byte value, in both byte orders, that is odd, at least 2001 bits long, has no factor below 2000 and at least 130 distinct byte values (72,327 candidates) was tried as a modulus, with exponents 3 and 65537, against the last 256 bytes of all four family `0x20` PAL images in both byte orders. No result had the long run of `0x00` or `0xff` bytes that PKCS #1 v1.5 padding or a zero-padded digest would leave. The same search finds a test key planted in a copy of the image. Compressed components were not expanded.
- MD5, SHA-1 and SHA-2 digests of each family `0x20` PAL image, from offsets 0, 16, `0x20`, `0x30` and `0x300` to each 16-byte boundary in its last `0x400` bytes, occur nowhere in the PROM in either byte order (first 12 bytes compared).

So no rule found here verifies all four PAL_A images. The processor does authenticate PAL: Intel specification update 251141-063, erratum 165 (p. 79), covers Itanium 9000 parts under PAL 7.46 while they are "authenticating PAL" (established). That it does so with a key held on the chip is inferred. An Intel description of the service, or the result of the call on a 9000-series part with an altered image, would settle the scheme. A model that returns `r1` = 0 for these images is a modelling choice, not a hardware fact.

**The other `br.ia` (established).** Each family `0x20` PAL_A has one `br.ia` of its own (7.46 at image `+0x7a0`, 1.08 at `+0x800`), with `r2` = `r3` = `r5` = 0. It hands over no image, so neither passes PAL_B to the service this way. How they choose, check and enter PAL_B is [below](#how-pal_a-746-and-108-enter-pal_b).

**Reset vector: `0xFFFFFFB0`, inferred.**
- The SHub 2 PROM has one generic PAL_A and one set of top-of-flash vectors for both families, and `0xFFFFFFB0` is the reset stub ([boot sequence](boot-sequence.md)). Established.
- Linux's KVM for IA-64, which needs hardware virtualisation that Madison lacks, starts a virtual boot processor at `0x80000000ffffffb0` (`PALE_RESET_ENTRY`, `arch/ia64/kvm/kvm-ia64.c`, Linux 3.2). That is what the software assumes of a virtual processor, not a measured address.
- The Itanium 9000 and 9100 datasheet 314054-002 (A.1.51, p. 102) says execution begins at the reset vector and gives no address.

A trace of the first fetch on a 9000-series part, or an Intel PAL document that numbers the vectors, would settle it.

## How PAL_A 7.46 and 1.08 enter PAL_B

Addresses are PAL_A 7.46's unless marked.

| Step | Fact | Rating |
|---|---|---|
| Choose | The loader (`0xffada800`) walks the FIT for type 1 entries and matches the image's family and model (header dword at `+0x10114`) against `cpuid[3]` | established |
| Check | A FIT checksum is verified when the entry's C_V bit is set. If it passes, or directly when C_V is clear (as for both family `0x20` PAL_B entries), it calls `0xffad9240` with the FIT entry | established |
| Accept | A non-zero result stores the image address in `msr[621]` (`0xffadaa30`) | established |
| Enter | When the loader returns 1, `cr.iva` = `msr[621]` with bit 63, and `br` goes to `cr.iva` + `0x10060` (`0xffad7bcc` to `0xffad7c0c`). That offset is a branch in PAL_B: `0xff948060` in 9.68, `0xffa10060` in 1.14 | established |

### The call through `0x48000000`

`0xffad9240` initialises an array, then, from `0xffad94d0`, does the following. PAL_A 1.08 has the same steps (routine `0xffae4650`, `cr.iip` load at `0xffae48f6`, word at `0xffae4acc`, `msr[621]` at `0xffae5e30`, jump at `0xffae2f7c`).

1. sets `cr.ipsr` to `psr.mc` alone (physical mode), `cr.iip` = `0xff000000` and `cr.ifs` to a valid empty frame;
2. clears `msr[259]` and `msr[263]`, sets `msr[759]` to `msr[758]` bits 4:0 with bit 1 set, sets `msr[640]` bit 0, and runs a `0x820a000010000000` array command;
3. if `msr[622]` bit 22 is clear, sets `r8` = 0 and skips the call;
4. else sets `r2` = the PAL_B address with bit 63, `r3` = its FIT size, `r5` = 2, `b0` = the bundle after the word, `srlz.i`, and executes the B-unit word `0x048000000` at `0xffad96bc`;
5. computes `r8 ^= 1`, clears `msr[759]` bit 1 and returns.

All of that is established as code.

| Fact | Rating |
|---|---|
| The word returns from interruption like `rfi`, taking PSR, IP and frame from `cr.ipsr`, `cr.iip` and `cr.ifs`, so control goes to `0xff000000`. Its other uses in PAL_A 7.46 (`0xffadbb4c`, `0xffadbbfc`) set those three registers first, and [PAL_B 5.73's](pal-instructions.md#62-the-b-unit-word-0x48000000) do the same | inferred |
| `0xff000000` holds an authentication service inside the processor, which returns through `b0` with `r8` = 0 to accept. The convention matches the generic PAL_A's `br.ia` with `r5` = 1; the skipped call also ends as accept | inferred |
| It is not the platform's flash: `0xff000000` is the start of the SHub 2 flash window, where the [variable log](prom-log-shub2.md#where) is, below the PROM image | established for the flash layout; that nothing there runs is inferred |
| What supplies the code at `0xff000000`, what `msr[759]` bit 1 and `msr[640]` bit 0 do, how the word differs from `rfi`, and what the service checks | unknown |

A model can treat the word, when `cr.iip` = `0xff000000`, as the service: leave PSR alone, set `r8` = 0 and continue at `b0`. That rests on the code alone, and accepts any image. A trace of the first fetch after the word on a 9000-series part would settle the target.

A nop at `0xffad96bc` also falls through to the same bundle, with `r8` holding an address that reads as accept. The word itself is what consumes `cr.iip`: run as Madison's return, it goes to `0xff000000` (seen on a model).

### The call with `r5` = 6

PAL_B makes the same kind of call with `r5` = 6 (1.14 `0xffa86f20`, 9.68 `0xff9bd700`). `cr.iip` = `0xff000000` is not left over: the same routine writes it earlier (1.14 `0xffa86890`, 9.68 `0xff9bd062`), with `cr.ipsr` = `psr.mc`, and sets `cr.ifs` = 0 just before the word.

| Register | `r5` = 1 (generic PAL_A `br.ia`) | `r5` = 2 (PAL_A, above) | `r5` = 6 (PAL_B) |
|---|---|---|---|
| `r2`, bit 63 set | PAL_A image | PAL_B image | an image inside PAL_B |
| `r3` | size in 16-byte units | size in 16-byte units | size in bytes, `0x80c0` |
| `r6` | | | end of the image + `0xf8` |
| `r4` | | | a buffer address |
| Accept | `r1` = 0 | `r8` = 0 | `r8` = 0 |

| Fact | Rating |
|---|---|
| The image is chosen by the `cpuid[3]` revision: 1.14 uses offset `0xb8d00` for revisions 0 and 1; 9.68 uses `0xba300` for 2 and 3 and `0xb2140` for 4, 5 and 7. Other revisions make no call. These are the steppings in the tables above, bar Montecito A1 | established |
| 256 high-entropy bytes follow each image, and `r6` points at their last quadword | established |
| They are its signature, and the image is a per-stepping patch the processor checks and loads | inferred |
| What it patches | unknown |
| The routine presets `r8` = 1 (1.14 `0xffa86720`). After the call it restores state and, unless `r8` is 0, spins for ever with code `0x7100003000010012`, 9.68 `0x7100003f00010012` (the test is at `0xffa872a0`, 9.68 `0xff9bda82`) | established |
| `r4` is `0xca2000`, after PAL writes `0xdeadbeef` into four 128-byte lines there with array command `0x830a000010000000`, or, when `msr[690]` bit 43 is set, an address at `msr[612]` << 9 + 2816 | established |
| `0x830a000010000000` writes the L2D (256 sets, 8 ways), so `r4` is a work buffer held in cache before there is memory | inferred |
| PAL_B executes `bsw.1` straight after the word, as it would if the word had loaded PSR (bank 0) from `cr.ipsr` | established for the instruction, the reason inferred |

PAL_B 9.68 also has a call with `r5` = 4 through the same routine (`0xff9b7150`): one of three 688-byte images, chosen by `msr[1176]` bits 31:28. Whether it runs on a boot is unknown.

A model can handle `r5` = 6 (and 4) like `r5` = 2: set `r8` = 0 and continue at `b0`. It loads nothing and accepts anything, an approximation resting on this code alone. Leaving `r8` alone reaches the spin.

### Every other use of the word

Counted by decoding every B slot of the four images, with the `cr.iip` source of each traced back (established). "Next" means `cr.iip` is set to the bundle after the word.

| `cr.iip` at the word | PAL_A 7.46 and 1.08, each | PAL_B 9.68 | PAL_B 1.14 | Around it |
|---|---|---|---|---|
| `0xff000000` | 1 | 1 | 1 | the service calls above and below; `r5` = 2, 4 or 6, `b0` = return |
| next bundle | 0 | 33 | 33 | a change of PSR in place: state switches, pairs that enter and leave a short stretch of code, the halt path |
| `b0`, the caller | 2 | 2 | 2 | return stubs that load a new PSR; a third copy of the same stub ends in `rfi` (`0xffadbc50`) |
| a computed handler | 0 | 2 | 0 | 9.68 `0xff9a27d0`, `0xff9a3310`: the old `cr.iip` and `cr.ipsr` are saved to MSRs, then the current PSR with bit 36 (`psr.it`) set at the first and cleared at the second |
| not written nearby | 0 | 11 | 11 | exits of register-restore routines, returning to the state already in `cr.iip` and `cr.ipsr`; the sibling arm of one ends in `rfi` (9.68 `0xff988550`) |

The word at 9.68 `0xff9b4ef0` (1.14 `0xffa7f620`), slot 2, is in the "next bundle" row. PAL sets `cr.iip` = `0xff9b4f00` with bit 63, `cr.ipsr` = `psr.bn` alone (interrupts and collection off, `ri` = 0), clears `cr.ifs.v`, writes `msr[759]` = `0x10`, sets `msr[640]` bit 0 (copying the old bit 0 to bit 1) and runs `srlz.i`. The code after it reads no `r8`, `r2` or `r3` left by the word before it calls `0xff9bdf40`; it clears `msr[258]` bit 10, which was set before the word.

| Fact | Rating |
|---|---|
| With `cr.iip` other than `0xff000000` the word acts as `rfi`: PSR from `cr.ipsr`, IP from `cr.iip`, the frame from `cr.ifs`. No register result is expected. It does not wait for an interrupt | inferred |
| `cr.iip` is what tells a service call from the other uses. `r5` is an argument to the code at `0xff000000`; elsewhere it is scratch | inferred |
| `msr[640]` bit 0 is set before service calls and most other uses alike, so it does not choose between them | established |
| `msr[759]` bit 1 is set before each service call and cleared after it, and no other use found sets it to a constant 1. Whether the processor needs it to reach `0xff000000` | unknown |
| What the word does that `rfi` does not, and why PAL sets `msr[258]` bits around some uses | unknown; an Intel PAL document or a trace on a 9000-series part would settle it |

A model can run the word as `rfi` whenever `cr.iip` is not `0xff000000`, with no other effect. Any extra effect the real word has is left out of such a model.

## The stop at PAL_B + `0x7100`

`0xff93f100` in PAL_B 9.68 and `0xffa07100` in 1.14 are the bundle `mov r7=0xcccc; br` to itself. It is a dead end that waits for nothing: PAL_B's handler for an interruption it did not expect. Madison's PAL_B has [the same routine](pal-b-halts.md). Addresses below are 9.68's, with 1.14's in brackets.

| Fact | Rating |
|---|---|
| PAL_B starts with an interruption vector table. A vector nothing handles sets `r30` to its own offset and branches to `0xff93ec10` (`0xffa06c10`), 50 branches in each image | established |
| `0xff93ec10` puts `cr.isr` in `r18`, `cr.iip` in `r21` and `cr.ipsr` in `r22`, then falls through to `0xff93f000` (`0xffa07000`). `r14`, `r15` and `cr.ifa` are not written | established |
| `0xff93f000` changes to physical mode with interruptions off through `0xff95e890` (`0xffa27a40`), reads the doubleword at FIT + `0x18`, and spins when its bit 25 is clear | established |
| `0xff95e890` is only that change of PSR: `rfi` to `b0` with `cr.ipsr` = `r28` (`ri` cleared), the frame kept and `r8` = 0. It reads no MSR, CPUID register or memory and does not set `r30`; `0xff93f000` carries the incoming `r30` across it in `r3` | established |

The other ways into `0xff93f000` are direct branches from PAL_B + `0x10090` and + `0x100a0`, one from the machine-check entry code (`0xff9a5eec`, `r30` = `0x10005` or `0x10006`) and a computed branch at `0xff9aa1cc` (`0xffaa4140` onward in 1.14). None is a PAL procedure, SAL cannot call the address as one, and the path tests nothing about boot or application processor. Whichever processor takes the interruption parks. Established as code.

### The FIT doubleword

`0xffffffe0` holds the FIT address with bit 63 set, `0x80000000ff400000`. FIT + `0x18` is the second doubleword of entry 1, which the SAL specification (245359-009, section 2.5, pp. 21 to 22) makes the first PAL_B entry. The routine reads that fixed position without walking the table, so in this image it reads the 5.73 entry whichever PAL_B runs: `0x000105730000aa14` (established). Bit 25 is in the entry's reserved byte (bits 31:24), not in the version, type, C_V or checksum fields. Clear, it gives the `0xcccc` spin. Set, it gives a loop at `0xff93f110` (`0xffa07110`) that arms `msr[522]` bit 62 and executes `0x108000000`, the [halt form](../../../devices/montecito/README.md#msrs-520-to-522-and-the-word-0x108000000) (established as code). Either way the processor does not leave. What the bit is meant to select is unknown; an Intel document on the reserved byte would settle it.

### Why a processor gets there at the switch to RAM

One model run was captured with its registers (not hardware): `r30` = `0x5a00`, the Unaligned Data Reference vector, `r14` = `r15` = 0, `r21` = `0x80000000ffa99990`, `r18` = `0x20400000000` (a read, slot 1) and `r22` = `0x120000002000` (`psr.ac` clear, `ri` = 1), with PAL_B 1.14.

| Fact | Rating |
|---|---|
| PAL_PROC index 258, PAL_TEST_PROC, goes to `0xff965c30`, which sets `cr.iva` to PAL_B's base (`0xff965d76`) and for phase two calls `0xff9cebe0` | established |
| The faulting instruction is `ldfd f7=[r39]` in the bundle at `0xffa99990` (9.68: `0xff9cfbd0`), in a test function (`0xffa98fd0`, 9.68 `0xff9cf370`) whose frame size matches the captured `cfm` | established |
| The test counts faults: `r14` = `1 << 48` says an unaligned fault is expected and `r15` counts them. Here it sets `r14` = 0, leaves `psr.ac` clear and requires no fault from four accesses, among them this 8-byte FP load one byte into a 16-byte block | established |
| So PAL expects the processor to complete that load, as [Itanium 2 does](../../../devices/montecito/README.md#unaligned-fp-loads). The model faulted, and with `r14` clear the handler took the fault as unexpected | established for the capture and the code |
| The 9.68 park on the model has the same cause (same code, same `r30`, `pr` and `cfm`; its `r21` was not captured) | inferred |
| SAL's caller of index 258 is at `0xff546470`, and this is the "testing CPU" step | inferred |

Why only one of the two processors stops, and which, is unknown: the capture does not show where the other was in the test sequence. A break at the faulting bundle on both processors would settle it. A test that completes with a wrong result returns from PAL_TEST_PROC instead; a catastrophic failure does not return (SDM vol 2, p. 2:463).

## Unknown

| Item | Route that would settle it |
|---|---|
| Name and contract of PAL index 522 | processor-specific PAL documentation for Itanium 2 or 9000; none found in the Library |
| Why the shim passes model 0 and not model 1 | no shipped text says; an earlier or later snprom build could show the history |
| What the SHub 1 generic PAL_A does on a family `0x20` FIT miss | read the miss path of the generic PAL_A |
| What runs at `0xff000000` when PAL_A 7.46 or 1.08 checks PAL_B | a fetch trace on a 9000-series part, or an Intel PAL document |
| What the `r5` = 6 image patches, and what the `r5` = 4 one is | an Intel PAL document, or the service's own behaviour on a part |
| What bit 25 of the FIT reserved byte selects | an Intel document on the FIT entry |
| Why one processor stops at PAL_B + `0x7100` and the other does not | break on both at the faulting bundle |
| Record consumers in SHub 1 SAL_B | read the callers of the search at `0xffaeb680` |
