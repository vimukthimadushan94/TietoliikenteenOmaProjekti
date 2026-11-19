import asyncio
import struct
from bleak import BleakClient

address = "DA:68:47:B5:26:F0"

ACCEL_UUID = "00001526-1212-efde-1523-785feabcd123"
global number
number = 0

def notification_handler(sender, data):
    if len(data) != 8:
        print("Unexpected data length:", len(data))
        return

    x, y, z, suunta = struct.unpack("<HHHH", data)

    print(f"X: {x}, Y: {y}, Z: {z}, Suunta: {suunta}")

async def main():
    async with BleakClient(address) as client:

        print("Connected!")

        await client.start_notify(
            ACCEL_UUID,
            notification_handler
        )

        print("Waiting for notifications...")

        await asyncio.sleep(60)

        await client.stop_notify(ACCEL_UUID)

asyncio.run(main())