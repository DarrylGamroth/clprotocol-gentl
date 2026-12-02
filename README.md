# CLProtocol GenTL Producer

[![CI](https://github.com/DarrylGamroth/clprotocol-gentl/actions/workflows/ci.yml/badge.svg)](https://github.com/DarrylGamroth/clprotocol-gentl/actions/workflows/ci.yml)
[![codecov](https://codecov.io/gh/DarrylGamroth/clprotocol-gentl/graph/badge.svg)](https://codecov.io/gh/DarrylGamroth/clprotocol-gentl)

`clprotocol-gentl.cti` exposes Camera Link camera control through GenTL.
Use it to load the camera's GenApi XML and access registers. The producer
reports zero data streams. Use the frame grabber's CTI for image capture.

## Build and install

```sh
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build
cmake --install build --prefix "$PWD/install"
```

CMake obtains the official EMVA CLProtocol and GenTL 1.6 headers. It uses
an installed GenTLProducerCore 0.2.7 or newer, a pinned revision, or a
checkout selected with `GENTL_PRODUCER_CORE_SOURCE_DIR`. For local headers,
set `CLPROTOCOL_INCLUDE_DIR` and `GenTLHeaders_ROOT`.

## Use with CLProtocol

1. Install the camera's CLProtocol driver under `Linux64_x64` or
   `Linux64_ARM` in a registration directory. Place accompanying XML in
   the registration directory.
2. Install the CLAllSerial runtime and the frame grabber's Camera Link serial
   module. Place the runtime in the platform subdirectory or on the dynamic
   loader's search path.
3. Set `GENICAM_CLPROTOCOL` to the registration directory and load the CTI
   in your consumer. If multiple templates are registered, set
   `CLPROTOCOL_GENTL_DEVICE_TEMPLATE` to the camera's advertised DeviceID
   template before discovery.

```sh
export GENICAM_CLPROTOCOL=/path/to/CLProtocol
iris-gentl info --cti "$PWD/build/clprotocol-gentl.cti" --json
iris-gentl get --cti "$PWD/build/clprotocol-gentl.cti" \
  --interface CameraLinkSerial --device CLSerial-0 DeviceSerialNumber
```

The `CLSerial-N` device suffix is the serial port index. Use
`CLPROTOCOL_GENTL_SERIAL` to select a serial library explicitly.
`CLPROTOCOL_GENTL_CONFIG` can assign different drivers to ports. Each
tab-separated row contains the port index, driver path or registered filename,
DeviceID template, optional GenApi port name, and optional byte order. The
defaults are `Device` and `little`.

The producer publishes driver-supplied or installed GenApi XML through local
file URLs valid until the camera connection closes.

## Test

Configure with `BUILD_TESTING=ON` and run
`ctest --test-dir build --output-on-failure`. Set
`CLPROTOCOL_GENTL_TEST_IRIS=OFF` to run the mock GenTL tests without Iris.
