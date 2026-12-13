import { media } from '@kit.MediaKit';

@Entry
@Component
struct ExternalAVPlayerVideoPage {
  private player?: media.AVPlayer;
  private videoUrl: string = 'https://example.com/video.mp4';

  async aboutToAppear(): Promise<void> {
    this.player = await media.createAVPlayer();
    // The player is idle here. Video owns the events below while it is bound.
    this.player.url = this.videoUrl;
  }

  async aboutToDisappear(): Promise<void> {
    // AVPlayer belongs to the page, not Video.
    await this.player?.release();
    this.player = undefined;
  }

  build() {
    if (this.player) {
      Video({
        player: this.player,
        events: {
          onStateChange: (state: media.AVPlayerState, reason: media.StateChangeReason) => {
            if (state === 'initialized') {
              // Video has already bound its Surface before this callback.
              this.player?.prepare().then(() => {
                this.player?.play();
              }).catch((error: BusinessError) => {
                console.error(`prepare failed: ${error.code}, ${error.message}`);
              });
            }
          },
          onError: (error: BusinessError) => {
            console.error(`playback failed: ${error.code}, ${error.message}`);
          },
          onTimeUpdate: (timeMs: number) => {
            console.info(`position: ${timeMs}`);
          },
          onDurationUpdate: (durationMs: number) => {
            console.info(`duration: ${durationMs}`);
          },
          onSeekDone: (positionMs: number) => {
            console.info(`seek done: ${positionMs}`);
          },
          onBufferingUpdate: (infoType: media.BufferingInfoType, value: number) => {
            console.info(`buffering: ${infoType}, ${value}`);
          },
          onStartRenderFrame: () => {
            console.info('first frame rendered');
          },
          onVideoSizeChange: (width: number, height: number) => {
            console.info(`video size: ${width}x${height}`);
          }
        }
      })
        .width('100%')
        .height(240)
    }
  }
}
