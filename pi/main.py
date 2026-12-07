import asyncio
from collections.abc import AsyncGenerator, AsyncIterable

import serial
import serial.tools.list_ports
from fastapi import FastAPI
from fastapi.sse import EventSourceResponse
from fastapi.staticfiles import StaticFiles

PORT = "/dev/serial0" # on the rpi0w2
BAUD = 115200

app = FastAPI()
app.mount("/", StaticFiles(directory="static"), name="static")


uart = serial.Serial(PORT, BAUD, timeout=0)

async def uart_reader(uart: serial.Serial) -> AsyncGenerator[str]:
    buf = bytearray()
    while True:
        if not uart:
            await asyncio.sleep(0)
            continue
        byte = uart.read(1)
        if not byte:
            await asyncio.sleep(0)
        elif byte == b'\n':
            yield buf.decode('utf-8').strip()
            buf.clear()
        else:
            buf.extend(byte)

# @reaktiv.Effect
# async def try_reconnect():
#     while not uart:
#         await asyncio.sleep(1)

@app.get("/")
def get_hom():
    return "Hello"

@app.post("/command")
def post_command(command: str):
    if uart:
        uart.write(command)

@app.get("/arduino/stream", response_class=EventSourceResponse)
async def get_arduio_stream() -> AsyncIterable[str]:
    async for message in uart_reader(uart):
        yield message
