// Mock AudioQueue so these tests need neither a device nor a working audio output.
#include <AudioToolbox/AudioToolbox.h>
#include <assert.h>
static int starts, allocated, fail_at, disposed;
static AudioQueueBufferRef buffers[17];
static OSStatus allocateBuffer(AudioQueueRef q, UInt32 n, AudioQueueBufferRef *out) {
    if (allocated == fail_at) return -1;
    *out = buffers[allocated++] = calloc(1,sizeof(AudioQueueBuffer)+n);
    const AudioQueueBuffer initial = { .mAudioDataBytesCapacity = n, .mAudioData = (*out)+1 };
    memcpy(*out, &initial, sizeof(initial));
    return 0;
}
static OSStatus disposeQueue(void) {
    while(allocated) free(buffers[--allocated]);
    disposed++;
    return 0;
}
#define AudioQueueAllocateBuffer allocateBuffer
#define AudioQueueNewOutput(a,b,c,d,e,f,g) (*(g)=(AudioQueueRef)1,0)
#define AudioQueueDispose(q,b) disposeQueue()
#define AudioQueueStart(q,b) (++starts,0)
#define AudioQueueEnqueueBuffer(...) ((void)0)
#define AudioQueueStop(...) ((void)0)
#include "../OpenParsec/audio.c"
int main(void) {
    struct audio *ctx;
    for(fail_at=0;fail_at<17;fail_at++) {
        audio_init(&ctx);
        assert(!ctx && !allocated && disposed==fail_at+1);
    }
    audio_init(&ctx);
    int16_t pcm[2048]={0};
    for(int i=0;i<4;i++) audio_cb(pcm,480,ctx);
    assert(starts==1 && ctx->queued_frames==1920);
    audio_queue_callback(ctx,ctx->q,ctx->audio_buf[0]);
    assert(ctx->queued_frames==1440);
    audio_queue_callback(ctx,ctx->q,ctx->silence_buf);
    assert(ctx->queued_frames==1440);
    audio_clear(&ctx);
    audio_cb(pcm,UINT32_MAX,ctx);
    assert(starts==2 && ctx->queued_frames==1024);
    disposeQueue();
    free(ctx);
}
