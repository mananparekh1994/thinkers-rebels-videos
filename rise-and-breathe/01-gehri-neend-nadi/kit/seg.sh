i=$1;a=$((i*3687+ (i>0?0:0)));b=$((a+3687));[ $b -gt 44250 ]&&b=44250;[ $i = 11 ]&&b=44250
X="-c:v libx264 -preset veryfast -crf 24.5 -aq-mode 3 -pix_fmt yuv420p -color_primaries bt709 -color_trc bt709 -colorspace bt709 -video_track_timescale 30000"
C="scale=out_color_matrix=bt709:out_range=tv,format=yuv420p"
if [ $i = 0 ];then ./r $a $b | ffmpeg -v error -y -f rawvideo -pix_fmt rgb24 -s 1920x1080 -r 30 -i - -framerate 30 -loop 1 -t 11 -i title.png -filter_complex "[1]format=rgba,fade=in:st=2:d=2:alpha=1,fade=out:st=8:d=2:alpha=1[t];[0][t]overlay=eof_action=pass:format=rgb,$C" $X s$i.tmp.mp4
else ./r $a $b | ffmpeg -v error -y -f rawvideo -pix_fmt rgb24 -s 1920x1080 -r 30 -i - -vf "$C" $X s$i.tmp.mp4;fi && mv s$i.tmp.mp4 s$i.mp4 && echo $i $(date +%T) $(stat -c %s s$i.mp4) >> seg.log
