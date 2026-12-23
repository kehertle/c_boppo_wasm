# Color Matcher

Change RGB buttons and try to match an example.

## Build

Run these commands from this directory.

    cmake -S . -B build
    cmake --build build

The activity is `build/button_lights.wasm`

## Upload new build

There are some issues with running boppo in the container. It is best to install and run the `boppo` command best outside docker.

Example loading the `color_matcher` activity:

Prereq ensure you have discovered and allowed your machine to connect to boppo
```
boppo discover wifi
```

Step 1 upload the new build
```
boppo wifi upload-file \
  --host-path build/activities/color_matcher/color_matcher.wasm \
  --device-path /sd/activities/user/wasm/color_matcher/color_matcher.wasm
done  [========================================================================================]  1.84 KiB/1.84 KiB  304 B/sUploaded build/activities/color_matcher/color_matcher.wasm -> /sd/activities/user/wasm/color_matcher/color_matcher.wasm
```

Step 2 start the activity
```
boppo wifi execute-command \
  "start wasm user/wasm/color_matcher/color_matcher.wasm"
Executed successfully%                                                                                                      
```

## Sync assets

```
boppo wifi sync-dir --host-dir /Users/kevin/dev/c_boppo_wasm/activities/color_matcher/assets --device-dir /sd/activities/user/wasm/color_matcher/assets
Uploaded /sd/activities/user/wasm/color_matcher/assets/color_mixer.qoa
Uploaded /sd/activities/user/wasm/color_matcher/assets/intro.qoa
Uploaded /sd/activities/user/wasm/color_matcher/assets/subtract.qoa
Uploaded /sd/activities/user/wasm/color_matcher/assets/add.qoa
Uploaded /sd/activities/user/wasm/color_matcher/assets/primary_color_explain.qoa
```