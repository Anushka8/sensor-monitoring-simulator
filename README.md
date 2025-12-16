# Sensor Monitoring Simulator

## Overview
- User enters number of sensors
- Sesnor information is displayed
- Interrupt is simulated with sensor reading update
- Sensor with maximum reading is displayed

## Build
- `gcc main.c -o main`
- './main'

## Breakdown

### Definitions
- Struct to store sensor information: `ID`, `reading`, `status flags` and value of the latest packet
- Union for latest packet information: allows interpreting packet as int, float, or raw bytes
- Enum to define flag status (`ACTIVE`, `ERROR`, `OVERFLOW`)

### Function Prototypes and Definitions
- `alloc_sensors` to initialize `n` sensors with default values. Uses `malloc` for dynamic memory allocation.
- `resize_sensors` to resize the memory allocated for the sensors. Uses `realloc`.
- `process_print_all` to print sensor information including ID, reading, and flags.
- `process_print_max` to print Sensor with the highest reading
- `execute` to execute functions using function pointer 
- `ISR_update` to update sensor reading when `newReadingFlag` is set.

### Main
- Takes number of sensors from user.
- Initiazizes reading and flag for all sensors and prints
- Simulates interrupt service routines
- Scheduler loop checks newReadingFlag and executes process_print_max.
- Frees dynamically allocated memory with free.

## Topics covered
- Dynamic memory allocation: `malloc`, `realloc` and `free`
- Function pointer: `void(*task)(struct Sensors*, int)`
- Atomic behavior: `atomic_int newReadingFlag` ensures safe ISR → main communication 
- Bit manipulation to set sensor flags

