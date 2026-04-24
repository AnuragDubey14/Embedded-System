Below is a **complete practical map of the functions** you get from **libmodbus**, especially for **RS-485 Modbus RTU and TCP**. I’ll group them by purpose so you understand *what you actually use in real projects*, not just a raw list.

---

# 🧠 1. Context (Session creation)

These create and manage a Modbus “session object” (`modbus_t *ctx`).

## 🔹 RTU (RS-485)

```c
modbus_new_rtu()
```

### Use:

Create connection over serial (RS-485)

---

## 🔹 TCP (Ethernet)

```c
modbus_new_tcp()
modbus_new_tcp_pi()
```

### Use:

Connect to Modbus TCP devices (PLC over LAN)

---

## 🔹 Free context cleanup

```c
modbus_free()
```

### Use:

Release memory of context

---

# 🔌 2. Connection control

## 🔹 Open connection

```c
modbus_connect()
```

### Use:

* Opens serial port or TCP socket
* Applies configuration

---

## 🔹 Close connection

```c
modbus_close()
```

### Use:

* Closes communication channel

---

# 🧑‍🏭 3. Slave selection (VERY important in RS-485)

```c
modbus_set_slave()
```

### Use:

Select device ID on RS-485 bus

👉 Example:

* PLC = 1
* Relay = 2
* Meter = 3

---

# ⏱️ 4. Timing control (critical in real systems)

## 🔹 Response timeout

```c
modbus_set_response_timeout()
modbus_get_response_timeout()
```

### Use:

* How long master waits for reply

---

## 🔹 Byte timeout

```c
modbus_set_byte_timeout()
modbus_get_byte_timeout()
```

### Use:

* Controls delay between bytes in a frame
* Helps in noisy RS-485 lines

---

# 🐞 5. Debugging

```c
modbus_set_debug()
```

### Use:

* Prints raw Modbus frames
* Shows CRC, requests, responses

👉 Very useful when:

* no response
* wrong slave ID
* wiring issues

---

# 📡 6. Read operations (Master → Slave)

These are the MOST used functions.

---

## 🔹 Holding registers (0x03)

```c
modbus_read_registers()
```

### Use:

* Read device parameters
* PLC registers
* configuration values

---

## 🔹 Input registers (0x04)

```c
modbus_read_input_registers()
```

### Use:

* Sensor values (read-only)
* temperature, pressure, etc.

---

## 🔹 Coils (0x01)

```c
modbus_read_bits()
```

### Use:

* Digital outputs (ON/OFF)

---

## 🔹 Discrete inputs (0x02)

```c
modbus_read_input_bits()
```

### Use:

* Digital inputs (switch status)

---

# ✍️ 7. Write operations (Master → Slave control)

---

## 🔹 Single register write

```c
modbus_write_register()
```

### Use:

* Set parameter (speed, mode, threshold)

---

## 🔹 Multiple registers write

```c
modbus_write_registers()
```

### Use:

* Bulk configuration

---

## 🔹 Single coil write

```c
modbus_write_bit()
```

### Use:

* Turn ON/OFF relay

---

## 🔹 Multiple coils write

```c
modbus_write_bits()
```

### Use:

* Control multiple outputs

---

# 🔧 8. Advanced control functions

---

## 🔹 Flush buffer

```c
modbus_flush()
```

### Use:

* Clear garbage data from serial buffer

---

## 🔹 Error recovery

```c
modbus_set_error_recovery()
```

### Use:

* Auto-reconnect
* recover from bus failure

---

## 🔹 RS-485 mode (if needed)

```c
modbus_rtu_set_serial_mode()
```

### Use:

* force RTU/ASCII mode (rare)

---

# 📊 9. Data handling helpers

These help manage memory buffers:

---

## 🔹 Mapping creation (server/slave mode)

```c
modbus_mapping_new()
modbus_mapping_free()
```

### Use:

Used when your program acts as a **Modbus slave/server**

---

# 🧑‍💻 10. Server (Slave mode functions)

If your Linux system acts like a device:

```c
modbus_receive()
modbus_reply()
modbus_reply_exception()
```

### Use:

* Build Modbus server (simulate PLC/device)

---

# ⚠️ 11. Error handling

## 🔹 Get error string

```c
modbus_strerror()
```

### Use:

Convert error code to readable text

---

## 🔹 Last error code

Handled internally via return values (`-1`)

---

# 🧠 REAL-WORLD GROUPING (IMPORTANT)

## ⚡ You only actually use ~10 functions daily:

### 🔌 Setup

* `modbus_new_rtu`
* `modbus_connect`
* `modbus_set_slave`

### 📡 Read

* `modbus_read_registers`
* `modbus_read_input_registers`
* `modbus_read_bits`

### ✍️ Write

* `modbus_write_registers`
* `modbus_write_bit`

### ⚙️ Control

* `modbus_set_response_timeout`
* `modbus_set_debug`

### 🧹 Cleanup

* `modbus_close`
* `modbus_free`

---

# 🧠 Mental model of libmodbus

Think of it like this:

```text
CREATE CONTEXT → CONNECT → SELECT SLAVE → READ/WRITE → CLOSE
```

Everything else is support tools.

---

# ⚡ RS-485 reality check

In real industrial systems:

* Most work = read registers
* 80% of bugs = timing + slave ID + wiring
* 20% = wrong API usage

---

# 🚀 If you want next level

I can help you with:

* 🔥 full Modbus RTU driver architecture (production grade)
* 📊 decoding floats/int32 from PLC registers
* 🔧 RS-485 wiring + termination troubleshooting
* 🧪 building a Modbus scanner tool in C
* ⚡ performance tuning for noisy industrial lines

Just tell 👍
