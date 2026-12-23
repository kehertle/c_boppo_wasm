# Boppo C bindings

[Boppo Wasm API](https://developer.boppo.com/docs/wasm/).

##  Docker

This is meant to use docker. 

.vscode directory provides settings to allow for intellisense without having to attach to a running dev container.

Step 1 is to build
```
docker compose -f docker/docker-compose.yaml build
```

Step 2 is to run
```
docker compose -f docker/docker-compose.yaml up -d
```

Step 3 is to run any command you want in the container.
```
docker compose -f docker/docker-compose.yaml exec bash
```

## Build from the repository root

    cmake -S . -B build
    cmake --build build

All the activities listed in the top level CMakeLists.txt will build. 

Refer to activities README.md for information as well.

## Upload an activity to the boppo

There are some issues with running boppo in the container. It is best to install and run the `boppo` command best outside docker.

Example loading the `color_matcher` activity.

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


## License

The bindings, activities, and build scripts are available under the [MIT License](LICENSE).
You may use, modify, distribute, and sell them for any purpose. Include the copyright
and permission notices with copies or substantial portions of the software.

The software is provided as is, without warranty. The license disclaims liability
for claims and damages to the extent permitted by law. Third-party tools and
dependencies retain their own licenses.
