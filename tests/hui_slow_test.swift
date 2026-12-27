import Foundation
import CoreMIDI

var client = MIDIClientRef()
var port = MIDIPortRef()

MIDIClientCreate("CueLampTest" as CFString, nil, nil, &client)
MIDIOutputPortCreate(client, "Output" as CFString, &port)

var destination = MIDIEndpointRef(0)

for i in 0..<MIDIGetNumberOfDestinations() {
    let endpoint = MIDIGetDestination(i)
    var name: Unmanaged<CFString>?

    MIDIObjectGetStringProperty(
        endpoint, kMIDIPropertyName, &name
    )

    let deviceName = name?.takeRetainedValue() as String? ?? ""
    print("MIDI device: \(deviceName)")

    if deviceName.localizedCaseInsensitiveContains("Pro Micro") {
        destination = endpoint
    }
}

guard destination != 0 else {
    print("Pro Micro not found")
    exit(1)
}

func send(_ bytes: [UInt8]) {
    var list = MIDIPacketList()
    let packet = MIDIPacketListInit(&list)

    _ = MIDIPacketListAdd(
        &list, MemoryLayout<MIDIPacketList>.size,
        packet, 0, bytes.count, bytes
    )

    let status = MIDISend(port, destination, &list)
    print("Send: \(bytes), status: \(status)")
}


func ping() {
    send([0x90, 0x00, 0x00])
}

func led(_ value: UInt8) {
    send([0xB0, 0x0C, 0x0E])
    send([0xB0, 0x2C, value])
}

func keepAlive(_ seconds: Int) {
    for _ in 0..<seconds {
        ping()
        Thread.sleep(forTimeInterval: 1)
    }
}

print("TEST 1: STOP")
ping()
led(0x43)
keepAlive(15)

print("TEST 2: STANDBY")
led(0x45)
keepAlive(15)

print("TEST 3: RECORDING")
led(0x44)
keepAlive(15)

print("TEST 4: STOP")
led(0x43)
keepAlive(15)

print("TEST 5: RECORDING")
led(0x45)
led(0x44)
keepAlive(15)

print("TEST 6: TIMEOUT")
Thread.sleep(forTimeInterval: 6)

print("TEST COMPLETE")
