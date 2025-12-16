#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdatomic.h>

/* ============================
   Definitions
   ============================ */

// Status flags (bit masks)
enum StatusFlag {
    ACTIVE   = (1 << 0),
    ERROR    = (1 << 1),
    OVERFLOW = (1 << 2),
};

// Packet representation
union Packet {
    int32_t id;
    float value;
    uint8_t bytes[4];
};

// Sensor structure
struct Sensor {
    int id;
    int reading;
    uint8_t flags;
    union Packet last_packet;
};

/* ============================
   Function Prototypes
   ============================ */

struct Sensor *alloc_sensors(int n);
struct Sensor *resize_sensors(struct Sensor *old, int oldSize, int newSize);

void process_print_all(struct Sensor *s, int n);
void process_print_max(struct Sensor *s, int n);

void execute(void (*func)(struct Sensor*, int), struct Sensor *s, int n);

// ISR simulation
void ISR_Update(struct Sensor *s, int n, int index, int newValue);

/* ============================
   Global atomic flag
   ============================ */

atomic_int newReadingFlag = 0;

/* ============================
   Function Definitions
   ============================ */

// Allocate and initialize sensors
struct Sensor *alloc_sensors(int n) {
    struct Sensor *s = malloc(n * sizeof(struct Sensor));
    if (!s) {
        printf("Allocation failed\n");
        return NULL;
    }

    for (int i = 0; i < n; i++) {
        s[i].id = i;
        s[i].reading = 0;
        s[i].flags = ACTIVE;
        s[i].last_packet.id = 0;
    }
    return s;
}

// Resize sensor array
struct Sensor *resize_sensors(struct Sensor *old, int oldSize, int newSize) {
    if (newSize == 0) {
        free(old);
        return NULL;
    }

    struct Sensor *temp = realloc(old, newSize * sizeof(struct Sensor));
    if (!temp) {
        printf("Reallocation failed\n");
        return old;
    }

    // Initialize new sensors
    if (newSize > oldSize) {
        for (int i = oldSize; i < newSize; i++) {
            temp[i].id = i;
            temp[i].reading = 0;
            temp[i].flags = ACTIVE;
            temp[i].last_packet.id = 0;
        }
    }
    return temp;
}

// Print all sensors
void process_print_all(struct Sensor *s, int n) {
    printf("\n--- Sensor List ---\n");
    for (int i = 0; i < n; i++) {
        printf("ID:%d  Reading:%d  Flags:0x%02X\n",
               s[i].id, s[i].reading, s[i].flags);
    }
}

// Find and print sensor with maximum reading
void process_print_max(struct Sensor *s, int n) {
    if (n <= 0) return;

    int max_idx = 0;
    for (int i = 1; i < n; i++) {
        if (s[i].reading > s[max_idx].reading) {
            max_idx = i;
        }
    }

    printf("\nHighest Reading Sensor:\n");
    printf("ID:%d  Reading:%d  Flags:0x%02X\n",
           s[max_idx].id, s[max_idx].reading, s[max_idx].flags);
}

// Function pointer executor
void execute(void (*func)(struct Sensor*, int), struct Sensor *s, int n) {
    func(s, n);
}

// ISR simulation
void ISR_Update(struct Sensor *s, int n, int index, int newValue) {
    if (!s || index < 0 || index >= n) return;

    // Minimal ISR logic
    s[index].reading = newValue;

    // Update flags
    if (newValue < 0)
        s[index].flags |= ERROR;
    else
        s[index].flags &= ~ERROR;

    // Store packet view
    s[index].last_packet.value = (float)newValue;

    // Notify scheduler
    atomic_store(&newReadingFlag, 1);
}

/* ============================
   Main
   ============================ */

int main(void) {
    int n;
    void (*task)(struct Sensor*, int);

    printf("Sensor Monitoring Simulator\n");
    printf("Enter number of sensors: ");
    scanf("%d", &n);

    if (n <= 0) {
        printf("Invalid sensor count\n");
        return 1;
    }

    struct Sensor *sensors = alloc_sensors(n);
    if (!sensors) return 1;

    // Initial print
    task = process_print_all;
    execute(task, sensors, n);

    /* ---- Simulated ISR calls ---- */
    printf("\nSimulating ISR updates...\n");
    ISR_Update(sensors, n, 1, 42);
    ISR_Update(sensors, n, 0, 100);
    ISR_Update(sensors, n, 2, -5);

    /* ---- Scheduler loop ---- */
    while (1) {
        if (atomic_load(&newReadingFlag)) {
            task = process_print_max;
            execute(task, sensors, n);

            atomic_store(&newReadingFlag, 0);
            break;   // stop simulation
        }
    }

    free(sensors);
    return 0;
}
