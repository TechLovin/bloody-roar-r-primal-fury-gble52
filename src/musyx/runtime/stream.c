#include "musyx/musyx.h"

#include "musyx/assert.h"
#include "musyx/hardware.h"
#include "musyx/snd.h"
#include "musyx/stream.h"
#include "musyx/synth.h"
#include "musyx/synthdata.h"
#include "musyx/voice.h"

#include "musyx/sal.h"

#if !defined(_DEBUG)
#include "dolphin/os.h"
#endif

// The Trilogy version also passes the voice
#define hwFlushStream(base, offset, bytes, handle, callback, user, voice)   hwFlushStream(base, offset, bytes, handle, callback, user)

static STREAM_INFO streamInfo[STREAM_MAX_SLOTS];

static u8 streamCallCnt = 0;
static u8 streamCallDelay = 0;
static u32 nextPublicID = 0;

void streamInit() {
  s32 i;
  streamCallCnt = 0;
  streamCallDelay = STREAM_UPDATE_DELAY;
  for (i = 0; i < synthInfo.voiceNum; ++i) {
    streamInfo[i].state = STREAM_STATE_FREE;
  }
  nextPublicID = 0;
}

void streamHandle() {
  u32 i;              // r25
  u32 cpos;           // r30
  u32 len;            // r29
  SAMPLE_INFO newsmp; // r1+0x8
  STREAM_INFO *si;    // r31
  float f;            // f31

  if (streamCallCnt != 0) {
    --streamCallCnt;
    return;
  }
  streamCallCnt = streamCallDelay;
  si = &streamInfo[0];
  for (i = 0; i < synthInfo.voiceNum; ++i, si++) {
    switch (si->state) {
    case STREAM_STATE_STARTING:
      newsmp.info = si->frq | 0x40000000;
      newsmp.addr = hwGetStreamPlayBuffer(si->hwStreamHandle);
      newsmp.offset = 0;
      newsmp.length = si->size;
      newsmp.loop = 0;
      newsmp.loopLength = si->size;

      si->adpcmInfo.loopPS = si->adpcmInfo.initialPS = *(u8 *)si->buffer;

      DCInvalidateRange(si->buffer, 1);

      switch (si->type) {
      case STREAM_TYPE_PCM16:
        newsmp.compType = SAMPLE_TYPE_PCM16;
        break;
      case STREAM_TYPE_ADPCM:
        newsmp.extraData = &si->adpcmInfo;
        newsmp.compType = SAMPLE_TYPE_ADPCM_STREAM;

        break;
      }
      // 1.5 Patch 2 (note 45): the stream voice is started with its synth voice ID
      hwInitSamplePlayback(si->voice, -1, &newsmp, 1, -1, -1, 1, 1 HW_INIT_SAMPLE_UNUSED_ARG(1));
      f = (si->frq / (float)synthInfo.mixFrq);
      hwSetPitch(si->voice, f * 4096.f);
      hwSetVolume(si->voice, 0, si->vol * (1 / 127.f), (si->pan << 16), (si->span << 16),
                  si->auxa * (1 / 127.f), si->auxb * (1 / 127.f));

      hwStart(si->voice, si->studio);
      si->state = STREAM_STATE_PLAYING;
      if (!(si->flags & SND_STREAM_MANUALARAMUPD)) {
        hwFlushStream(si->buffer, 0, si->bytes, si->hwStreamHandle, NULL, 0, si->voice);
      }
      break;
    case STREAM_STATE_PLAYING: {
      cpos = hwGetPos(si->voice);

      if (si->type == STREAM_TYPE_ADPCM) {
        cpos = (cpos / SND_STREAM_ADPCM_BLKSIZE) * SND_STREAM_ADPCM_BLKSIZE;
      }

      if (si->last != cpos) {
        if (si->last < cpos) {
          switch (si->type) {
          case STREAM_TYPE_PCM16: {
            if ((len = si->updateFunction(si->buffer + si->last, cpos - si->last, NULL, 0,
                                          si->user)) != 0 &&
                si->state == STREAM_STATE_PLAYING) {
              cpos = (si->last + len) % si->size;
              if (!(si->flags & SND_STREAM_MANUALARAMUPD)) {
                if (cpos != 0) {
                  hwFlushStream(si->buffer, si->last * 2, (cpos - si->last) * 2, si->hwStreamHandle,
                                NULL, 0, si->voice);
                } else {
                  hwFlushStream(si->buffer, si->last * 2, (si->size - si->last) * 2,
                                si->hwStreamHandle, NULL, 0, si->voice);
                }
              }

              si->last = cpos;
            }
          } break;
          case STREAM_TYPE_ADPCM: {
            u32 off = (si->last / SND_STREAM_ADPCM_BLKSIZE) * SND_STREAM_ADPCM_BLKBYTES;
            if ((len = si->updateFunction((void *)((size_t)si->buffer + off), cpos - si->last, NULL,
                                          0, si->user)) != 0 &&
                si->state == STREAM_STATE_PLAYING) {
              cpos = (si->last + len) % si->size;

              if (!(si->flags & SND_STREAM_MANUALARAMUPD)) {
                if (cpos != 0) {
                  hwFlushStream(
                      si->buffer, off,
                      ((cpos + 13) / SND_STREAM_ADPCM_BLKSIZE) * SND_STREAM_ADPCM_BLKBYTES - off,
                      si->hwStreamHandle, NULL, 0, si->voice);
                } else {
                  hwFlushStream(si->buffer, off, (si->bytes) - off, si->hwStreamHandle, NULL, 0,
                                si->voice);
                }
              }
              si->last = cpos;
            }
          } break;
          }
        } else if (cpos == 0) {
          // 1.5 Patch 2 (note 45): flush only the part of the buffer that was written
          switch (si->type) {
          case STREAM_TYPE_PCM16:
            if ((len = si->updateFunction(si->buffer + si->last, si->size - si->last, NULL, 0,
                                          si->user)) &&
                si->state == STREAM_STATE_PLAYING) {
              cpos = (si->last + len) % si->size;
              if (!(si->flags & SND_STREAM_MANUALARAMUPD)) {
                if (cpos == 0) {
                  hwFlushStream(si->buffer, si->last * 2, si->bytes - (si->last * 2),
                                si->hwStreamHandle, NULL, 0, si->voice);
                } else {
                  hwFlushStream(si->buffer, si->last * 2, (cpos - si->last) * 2, si->hwStreamHandle,
                                NULL, 0, si->voice);
                }
              }
              si->last = cpos;
            }
            break;
          case STREAM_TYPE_ADPCM: {
            u32 off = ((si->last / SND_STREAM_ADPCM_BLKSIZE) * SND_STREAM_ADPCM_BLKBYTES);
            if ((len = si->updateFunction((void *)((size_t)si->buffer + off), si->size - si->last,
                                          NULL, 0, si->user)) &&
                si->state == STREAM_STATE_PLAYING) {
              cpos = (si->last + len) % si->size;
              if (!(si->flags & SND_STREAM_MANUALARAMUPD)) {
                if (cpos == 0) {
                  hwFlushStream(si->buffer, off, si->bytes - off, si->hwStreamHandle, NULL, 0,
                                si->voice);
                } else {
                  hwFlushStream(
                      si->buffer, off,
                      ((cpos + 13) / SND_STREAM_ADPCM_BLKSIZE) * SND_STREAM_ADPCM_BLKBYTES - off,
                      si->hwStreamHandle, NULL, 0, si->voice);
                }
              }

              si->last = cpos;
            }
          } break;
          }
        } else {
          switch (si->type) {
          case STREAM_TYPE_PCM16:
            if ((len = si->updateFunction(si->buffer + si->last, si->size - si->last, si->buffer,
                                          cpos, si->user)) &&
                si->state == STREAM_STATE_PLAYING) {
              cpos = (si->last + len) % si->size;

              if (!(si->flags & SND_STREAM_MANUALARAMUPD)) {
                if (len > si->size - si->last) {
                  hwFlushStream(si->buffer, si->last * 2, (si->bytes - si->last * 2),
                                si->hwStreamHandle, NULL, 0, si->voice);
                  hwFlushStream(si->buffer, 0, cpos * 2, si->hwStreamHandle, NULL, 0, si->voice);

                } else if (cpos == 0) {
                  hwFlushStream(si->buffer, si->last * 2, (si->bytes - si->last * 2),
                                si->hwStreamHandle, NULL, 0, si->voice);
                } else {
                  hwFlushStream(si->buffer, si->last * 2, (cpos - si->last) * 2, si->hwStreamHandle,
                                NULL, 0, si->voice);
                }
              }
              si->last = cpos;
            }
            break;
          case STREAM_TYPE_ADPCM: {
            u32 off = (si->last / SND_STREAM_ADPCM_BLKSIZE) * SND_STREAM_ADPCM_BLKBYTES;
            if ((len = si->updateFunction((void *)((size_t)si->buffer + off), si->size - si->last,
                                          si->buffer, cpos, si->user)) &&
                si->state == STREAM_STATE_PLAYING) {
              cpos = (si->last + len) % si->size;

              if (!(si->flags & SND_STREAM_MANUALARAMUPD)) {
                if (len > si->size - si->last) {
                  hwFlushStream(si->buffer, off, si->bytes - off, si->hwStreamHandle, NULL, 0,
                                si->voice);
                  hwFlushStream(si->buffer, 0, (cpos / SND_STREAM_ADPCM_BLKSIZE) << 3,
                                si->hwStreamHandle, NULL, 0, si->voice);
                } else if (cpos == 0) {
                  hwFlushStream(si->buffer, off, si->bytes - off, si->hwStreamHandle, NULL, 0,
                                si->voice);
                } else {
                  hwFlushStream(
                      si->buffer, off,
                      ((cpos + 13) / SND_STREAM_ADPCM_BLKSIZE) * SND_STREAM_ADPCM_BLKBYTES - off,
                      si->hwStreamHandle, NULL, 0, si->voice);
                }
              }
              si->last = cpos;
            }

          } break;
          }
        }

        if (si->state == STREAM_STATE_PLAYING && !(si->flags & SND_STREAM_MANUALARAMUPD) &&
            si->type == STREAM_TYPE_ADPCM) {

          hwSetStreamLoopPS(si->voice, *(u32 *)OSCachedToUncached(si->buffer) >> 24);
        }
      }
    } break;
    }
  }
}

void streamCorrectLoops() {}

void streamKill(u32 voice) {
  STREAM_INFO *si;
  si = &streamInfo[voice];
  switch (si->state) {
  case STREAM_STATE_STARTING:
  case STREAM_STATE_PLAYING:
    if (si->state == STREAM_STATE_PLAYING) {
      voiceUnblock(si->voice);
    }
    si->state = STREAM_STATE_INACTIVE;
    si->updateFunction(NULL, 0, NULL, 0, si->user);
    break;
  default:
    break;
  }
}

static u32 GetPrivateIndex(u32 publicID) {
  u32 i; // r31
  for (i = 0; i < STREAM_MAX_SLOTS; ++i) {
    if (streamInfo[i].state != STREAM_STATE_FREE && publicID == streamInfo[i].stid) {
      return i;
    }
  }

  return -1;
}

static u32 GeneratePublicID() {
  u32 id; // r30
  u32 i;  // r31

  do {
    if ((id = nextPublicID++) == -1) {
      id = nextPublicID++;
    }
    for (i = 0; i < STREAM_MAX_SLOTS; ++i) {
      if (streamInfo[i].state != STREAM_STATE_FREE && id == streamInfo[i].stid) {
        break;
      }
    }
  } while (i != STREAM_MAX_SLOTS);

  return id;
}

u32 sndStreamCallbackFrq(u32 msTime) {
  s32 time; // r31
  time = ((msTime * 2 + 5) / 10) - 1;
  streamCallDelay = time < 0 ? 0 : time;
  return (streamCallDelay + 1) * 5;
}

void sndStreamARAMUpdate(u32 stid, u32 off1, u32 len1, u32 off2, u32 len2) {
  u32 i; // r30

  MUSY_ASSERT_MSG(sndActive, "Sound system is not initialized.");
  hwDisableIrq();
  i = GetPrivateIndex(stid);
  if (i != -1) {
    switch (streamInfo[i].type) {
    case STREAM_TYPE_PCM16:
      off1 *= 2;
      len1 *= 2;
      off2 *= 2;
      len2 *= 2;
      break;
    case STREAM_TYPE_ADPCM:
      off1 = (off1 / SND_STREAM_ADPCM_BLKSIZE) * SND_STREAM_ADPCM_BLKBYTES;
      len1 = ((len1 + 13) / SND_STREAM_ADPCM_BLKSIZE) * SND_STREAM_ADPCM_BLKBYTES;
      off2 = (off2 / SND_STREAM_ADPCM_BLKSIZE) * SND_STREAM_ADPCM_BLKBYTES;
      len2 = ((len2 + 13) / SND_STREAM_ADPCM_BLKSIZE) * SND_STREAM_ADPCM_BLKBYTES;
      break;
    }

    if (len1 != 0) {
      hwFlushStream(streamInfo[i].buffer, off1, len1, streamInfo[i].hwStreamHandle, 0, 0, -1);
    }

    if (len2 != 0) {
      hwFlushStream(streamInfo[i].buffer, off2, len2, streamInfo[i].hwStreamHandle, 0, 0, -1);
    }

    if (streamInfo[i].type == STREAM_TYPE_ADPCM) {
      hwSetStreamLoopPS(streamInfo[i].voice,
                        *(u32 *)MUSY_CACHED_TO_UNCACHED_ADDR(streamInfo[i].buffer) >> 24);
    }
  } else {
    MUSY_DEBUG("ID is invalid.\n");
  }
  hwEnableIrq();
}

static void CheckOutputMode(u8 *pan, u8 *span) {
  if (synthIsMono) {
    *pan = 64;
    *span = 0;
  } else if (!synthHasSurround) {
    *span = 0;
  }
}

SND_STREAMID sndStreamAllocEx(u8 prio, void *buffer, u32 samples, u32 frq, u8 vol, u8 pan, u8 span,
                              u8 auxa, u8 auxb, u8 studio, u32 flags,
                              u32 (*updateFunction)(void *buffer1, u32 len1, void *buffer2,
                                                    u32 len2, u32 user),
                              u32 user, SND_ADPCMSTREAM_INFO *adpcmInfo) {
  u32 stid;  // r29
  u32 i;     // r31
  u32 bytes; // r25
  u32 j;     // r28
  MUSY_ASSERT_MSG(sndActive, "Sound system is not initialized.");
  hwDisableIrq();

  for (i = 0; i < STREAM_MAX_SLOTS; ++i) {
    if (streamInfo[i].state == STREAM_STATE_FREE) {
      break;
    }
  }

  if (i != STREAM_MAX_SLOTS) {
    stid = GeneratePublicID();
    streamInfo[i].stid = stid;
    streamInfo[i].flags = flags;
    bytes = sndStreamAllocLength(samples, flags);
    streamInfo[i].buffer = (s16 *)buffer;
    streamInfo[i].size = samples;
    streamInfo[i].bytes = bytes;
    streamInfo[i].updateFunction = updateFunction;
    streamInfo[i].voice = -1;
    if (flags & SND_STREAM_ADPCM) {
      if (adpcmInfo != NULL) {
        for (j = 0; j < 8; j++) {
          streamInfo[i].adpcmInfo.coefTab[j][0] = adpcmInfo->coefTab[j][0];
          streamInfo[i].adpcmInfo.coefTab[j][1] = adpcmInfo->coefTab[j][1];
        }
        streamInfo[i].adpcmInfo.numCoef = 8;
      }
      streamInfo[i].type = STREAM_TYPE_ADPCM;
    } else {
      streamInfo[i].type = STREAM_TYPE_PCM16;
    }

    streamInfo[i].frq = frq;
    streamInfo[i].studio = studio;
    streamInfo[i].prio = prio;
    CheckOutputMode(&pan, &span);
    streamInfo[i].vol = vol;
    streamInfo[i].pan = pan;
    streamInfo[i].span = span;
    streamInfo[i].auxa = auxa;
    streamInfo[i].auxb = auxb;
    streamInfo[i].user = user;
    streamInfo[i].nextStreamHandle = -1;
    streamInfo[i].state = STREAM_STATE_INACTIVE;
    if ((streamInfo[i].hwStreamHandle = hwInitStream(bytes)) != HW_STREAM_BUFFER_INVALID) {
      if (!(flags & SND_STREAM_INACTIVE) && !sndStreamActivate(stid)) {
        MUSY_DEBUG("No voice could be allocated for streaming.\n");
        stid = -1;
      }
    } else {
      MUSY_DEBUG("No ARAM memory could be allocated for streaming.\n");
      stid = -1;
    }
    if (stid == -1) {
      streamInfo[i].state = STREAM_STATE_FREE;
    }
  } else {
    stid = -1;
  }

  hwEnableIrq();

  return stid;
}

u32 sndStreamAllocStereo(u8 prio, void *lBuffer, void *rBuffer, u32 samples, u32 frq, u8 vol,
                         u8 pan, u8 span, u8 auxa, u8 auxb, u8 studio, u32 flags,
                         SND_STREAM_UPDATE_CALLBACK updateFunction, u32 lUser, u32 rUser,
                         SND_ADPCMSTREAM_INFO *adpcmInfoL, SND_ADPCMSTREAM_INFO *adpcmInfoR) {
  u32 stid[2]; // r1+0x38
  s16 rPan;    // r31
  s16 lPan;    // r30

  lPan = pan - 64;
  lPan = lPan < 0 ? 0 : lPan > 127 ? 127 : lPan;
  rPan = pan + 64;
  rPan = rPan < 0 ? 0 : rPan > 127 ? 127 : rPan;

  hwDisableIrq();

  if ((stid[0] = sndStreamAllocEx(prio, lBuffer, samples, frq, vol, lPan, span, auxa, auxb, studio,
                                  flags, updateFunction, lUser, adpcmInfoL)) != 0xFFFFFFFF) {
    if ((stid[1] = sndStreamAllocEx(prio, rBuffer, samples, frq, vol, rPan, span, auxa, auxb,
                                    studio, flags, updateFunction, rUser, adpcmInfoR)) ==
        0xFFFFFFFF) {
      sndStreamFree(stid[0]);
      hwEnableIrq();
      return 0xFFFFFFFF;
    }

    streamInfo[GetPrivateIndex(stid[0])].nextStreamHandle = stid[1];
  }

  hwEnableIrq();
  return stid[0];
}

u32 sndStreamAllocLength(u32 num, u32 flags) {
  if (flags & SND_STREAM_ADPCM) {
    return (((num + 13) / SND_STREAM_ADPCM_BLKSIZE) * SND_STREAM_ADPCM_BLKBYTES + 31) & ~31;
  }

  return (num * 2 + 31) & ~31;
}

void sndStreamADPCMParameter(u32 stid, SND_ADPCMSTREAM_INFO *adpcmInfo) {
  u32 j; // r31
  u32 i; // r30
  MUSY_ASSERT_MSG(sndActive, "Sound system is not initialized.");
  hwDisableIrq();
  i = GetPrivateIndex(stid);
  if (i != -1) {
    for (j = 0; j < 8; ++j) {
      streamInfo[i].adpcmInfo.coefTab[j][0] = adpcmInfo->coefTab[j][0];
      streamInfo[i].adpcmInfo.coefTab[j][1] = adpcmInfo->coefTab[j][1];
    }
    streamInfo[i].adpcmInfo.numCoef = 8;
    if (streamInfo[i].nextStreamHandle != 0xffffffff) {
      sndStreamADPCMParameter(streamInfo[i].nextStreamHandle, adpcmInfo);
    }
  } else {
    MUSY_DEBUG("ID is invalid.\n");
  }
  hwEnableIrq();
}

void sndStreamMixParameter(u32 stid, u8 vol, u8 pan, u8 span, u8 fxvol) {
  u32 i; // r31
  MUSY_ASSERT_MSG(sndActive, "Sound system is not initialized.");
  hwDisableIrq();
  i = GetPrivateIndex(stid);

  if (i != -1) {
    CheckOutputMode(&pan, &span);
    streamInfo[i].vol = vol;
    streamInfo[i].pan = pan;
    streamInfo[i].span = span;
    streamInfo[i].auxa = fxvol;
    streamInfo[i].auxb = 0;
    hwSetVolume(streamInfo[i].voice, 0, vol * (1 / 127.f), (pan << 16), (span << 16),
                fxvol * (1 / 127.f), 0.f);

    if (streamInfo[i].nextStreamHandle != -1) {
      sndStreamMixParameter(streamInfo[i].nextStreamHandle, vol, pan, span, fxvol);
    }
  } else {
    MUSY_DEBUG("ID is invalid.\n");
  }
  hwEnableIrq();
}

void sndStreamMixParameterEx(u32 stid, u8 vol, u8 pan, u8 span, u8 auxa, u8 auxb) {
  u32 i; // r31
  MUSY_ASSERT_MSG(sndActive, "Sound system is not initialized.");
  hwDisableIrq();
  i = GetPrivateIndex(stid);
  if (i != -1) {
    streamInfo[i].vol = vol;
    streamInfo[i].pan = pan;
    streamInfo[i].span = span;
    streamInfo[i].auxa = auxa;
    streamInfo[i].auxb = auxb;
    if (streamInfo[i].state == STREAM_STATE_PLAYING) {
      hwSetVolume(streamInfo[i].voice, 0, vol * (1 / 127.f), (pan << 16), (span << 16),
                  auxa * (1 / 127.f), auxb * (1 / 127.f));
    }

    if (streamInfo[i].nextStreamHandle != -1) {
      sndStreamMixParameterEx(streamInfo[i].nextStreamHandle, vol, pan, span, auxa, auxb);
    }

  } else {
    MUSY_DEBUG("ID is invalid.\n");
  }

  hwEnableIrq();
}

void sndStreamFrq(u32 stid, u32 frq) {
  u32 i;     // r31
  u16 pitch; // r27

  MUSY_ASSERT_MSG(sndActive, "Sound system is not initialized.");
  hwDisableIrq();
  i = GetPrivateIndex(stid);
  if (i != -1) {
    streamInfo[i].frq = frq;
    if (streamInfo[i].state == STREAM_STATE_PLAYING) {
      pitch = (4096.f * frq) / synthInfo.mixFrq;
      hwSetPitch(streamInfo[i].voice, pitch);
    }

    if (streamInfo[i].nextStreamHandle != 0xffffffff) {
      sndStreamFrq(streamInfo[i].nextStreamHandle, frq);
    }
  } else {
    MUSY_DEBUG("ID is invalid.\n");
  }

  hwEnableIrq();
}

void sndStreamFree(SND_STREAMID stid) {
  u32 i; // r31
  MUSY_ASSERT_MSG(sndActive, "Sound system is not initialized.");
  hwDisableIrq();
  i = GetPrivateIndex(stid);
  if (i != -1) {
    sndStreamDeactivate(stid);
    hwExitStream(streamInfo[i].hwStreamHandle);
    if (streamInfo[i].nextStreamHandle != 0xffffffff) {
      sndStreamFree(streamInfo[i].nextStreamHandle);
    }

    streamInfo[i].state = STREAM_STATE_FREE;
  } else {
    MUSY_DEBUG("ID is invalid.\n");
  }

  hwEnableIrq();
}

bool sndStreamActivate(SND_STREAMID stid) {
  u32 i;            // r31
  bool ret = FALSE; // r28

  MUSY_ASSERT_MSG(sndActive, "Sound system is not initialized.");
  hwDisableIrq();
  i = GetPrivateIndex(stid);
  if (i != -1) {
    if (streamInfo[i].state == STREAM_STATE_INACTIVE) {
      if ((streamInfo[i].voice = voiceBlock(streamInfo[i].prio)) == -1) {
        MUSY_DEBUG("No voice could be allocated for streaming.\n");
        hwEnableIrq();
        return 0;
      }

      streamInfo[i].last = 0;
      streamInfo[i].state = STREAM_STATE_STARTING;
    } else {
      MUSY_DEBUG("Stream is already active.\n");
    }

    if (streamInfo[i].nextStreamHandle != 0xffffffff) {
      ret = sndStreamActivate(streamInfo[i].nextStreamHandle);
    } else {
      ret = TRUE;
    }
  } else {
    MUSY_DEBUG("ID is invalid.\n");
  }
  hwEnableIrq();
  return ret;
}

void sndStreamDeactivate(u32 stid) {
  u32 i; // r31
  MUSY_ASSERT_MSG(sndActive, "Sound system is not initialized.");
  hwDisableIrq();
  i = GetPrivateIndex(stid);
  if (i != -1) {
    if (streamInfo[i].state == STREAM_STATE_STARTING ||
        streamInfo[i].state == STREAM_STATE_PLAYING) {
      // 1.5 Patch 2 (note 46): a starting stream's voice stayed blocked until the next frame
      if (streamInfo[i].state == STREAM_STATE_PLAYING) {
        voiceUnblock(streamInfo[i].voice);
      }
      streamInfo[i].state = STREAM_STATE_INACTIVE;
    }

    if (streamInfo[i].nextStreamHandle != 0xffffffff) {
      sndStreamDeactivate(streamInfo[i].nextStreamHandle);
    }
  } else {
    MUSY_DEBUG("ID is invalid.\n");
  }

  hwEnableIrq();
}

