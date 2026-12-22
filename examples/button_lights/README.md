# Button lights

Run these commands from this directory.

    cmake -S . -B build
    cmake --build build

The activity is `build/button_lights.wasm`. It needs no assets.
Hold one or more buttons to turn them green. Release to return to dim blue.
The activity returns when Boppo sends an exit event.
