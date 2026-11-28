# T-611: Atlas's hardware H.264 recipe, weighed (2026-11-27)

Read by an Opus subagent from Atlas's sources in the workspace (Fable out of credit); the points that changed the probe
were checked against `tools/device/omx-probe/omx-probe.c` by hand. File references are to
`~/eclipse-workspace/Jihad/Atlas/atlas-wpe-backend/` unless named.

**Not shipped.** Atlas's released ipks (0.9.10 to 0.9.12) carry the unpatched `libgstomx.so` (1.20.0, no NV12_64Z32, no
copy-output switch) and no `libgstmdpdetile`: the recipe was proven only in development deploys (Atlas commits 2edb32e,
97b55e8, 2026-07-05/06). End to end it gave about 6 pictures a second, held by WebKit's GL readback, not the decoder.

**How Atlas drives the decoder.** `/usr/lib/libOmxCore.so`, `OMX.qcom.video.decoder.avc`, ports 0 and 1, gst-omx's
hacks `no-disable-outport;height-multiple-16;ensure-buffer-count-actual` (its gstomx.conf). No Qualcomm extension
index, no pmem platform-private data (libOmxVdec answers "get_extension_index: Error, Not implemented"). Both ports by
OMX_AllocateBuffer, a copy out of each picture. Input Annex-B, one access unit a buffer, headers as CODECCONFIG. Output
colour 0x7FA30C03/04 = NV12 in 64x32 tiles; 0x7FA30C00 = linear NV21 (`patches/gst-omx-...-hwdecode.patch`:132-145).
The port change: this component goes on filling output buffers given back after the event: Atlas drops them and never
gives them back, disables the port, waits for every buffer, frees them; otherwise pmem leaks and the reallocation
fails with OMX_ErrorInsufficientResources above 320 rows (patch:15-18, 35-123).

**De-tiling.** `/dev/msm_rotator`, source format 12 to destination 5 at the coded size rounded to 64x32, both buffers
from `/dev/pmem_adsp`: 2.6 ms a picture at 640 wide, 9.8 ms at 720 rows in hardware (`gst-mdpdetile/README.md`), plus
three CPU copies. Device nodes: `/dev/msm_vidc_dec`, `/dev/pmem_smipool` (decoder output, shared with GL surfaces),
`/dev/pmem_adsp`, `/dev/msm_rotator`; one decoder instance on the device (Flash and mediad use it too). Atlas runs as
root. Nothing on the lost pmem arena (memory `touchpad-hw-h264-decoder-dies-until-reboot`).

**What changed in the probe (2026-11-27 evening, `c0686d54` and after):** no picture given back once the port has
changed (verified: the probe did so at three places); every output buffer waited for at the disable, none freed under
the component; the port's definition set back before it is enabled (ensure-buffer-count-actual); only a definition
change reconfigures (not a crop); the input height a multiple of 16; an access unit larger than the input buffer said,
not read as the end; the output's colour formats listed, and a third decode asks for 0x7FA30C00 (linear: no
de-tiling). Queued as `docs/rounds/t594-2026-11-27/probe.sh`.

**For Jihad (T-695).** UXP already builds the generic OpenMAX IL decoder (`dom/media/platforms/omx/OmxDataDecoder`,
`OmxPromiseLayer`, its YUV420 picture copy); its platform layer is a stub (`OmxPlatformLayer::Create` returns null)
and `PDMFactory` never creates `OmxDecoderModule`. The module is: a Qualcomm platform layer (the core loaded in the
daemon: libOmxVdec needs only pthread, rt, stdc++, OmxCore, gcc_s and c, no PmLogLib), Atlas's port-change order, the
output to I420 (linear NV21 if the component gives it, else a de-tile: one NEON pass or the rotator fed from the
decoder's own pmem, never Atlas's three copies), AVCC to Annex-B (the H264Converter wrapper), the factory's hook behind
a setting, and the fallback to software when the decoder cannot be opened (the dead arena, the one instance held by
Flash). Risks: the dead arena for a whole boot, the reallocation above 320 rows, the one instance, seek and flush
(absent from Atlas), tile offsets at widths not a multiple of 128.
