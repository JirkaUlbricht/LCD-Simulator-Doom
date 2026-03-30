# Doom on a LCD Simulator

I made Doom run on an OpenCV LCD simulator, yes really

> [!INFO]
> Controls can feel a bit slow, if you can improve them then feel free to submit a pull request :)

## Prerequisites
You need sudo access tu run the `setup.sh` and `run_pipeline.sh`

## Dependencies
- build-essential
- libopencv-dev
- python3-venv
- python3-pip
- xvfb
- chocolate-doom

## Setup
1. Clone the repo where you wish
2. Run `setup.sh`
3. After setup finishes, run `run_pipeline.sh`
4. Enjoy :)

> [!NOTE]
> If you are having issues with `setup.sh` and `run_pipeline.sh`, then run `sed -i 's/\r$//' filename.sh`

## Credits and disclaimer
I do not claim any credit for the DOOM game and the `doom1.wad` file or dependencies, all credits go to their respective creators.

Made by [Gottchabeach](https://github.com/JirkaUlbricht)
