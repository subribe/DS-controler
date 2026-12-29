"""python odczyt.py 192.168.1.123"""
import json
import sys
import urllib.request

host = sys.argv[1] if len(sys.argv) > 1 else "ds-controler.local"
with urllib.request.urlopen(f"http://{host}/api/temperatures", timeout=5) as response:
    data = json.load(response)
for probe in data["sensors"]:
    value = f"{probe['temperature']:.2f} °C" if probe["available"] else "N/A"
    print(f"{probe['number']:02d} {probe['name']} {value}")
for channel in data["io"]:
    print(channel["type"], channel["name"], channel["value"])
