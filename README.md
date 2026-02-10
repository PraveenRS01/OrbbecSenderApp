# Orbbec Sender App – Networked RGB-D Sensor Streaming

## Overview
This repository contains a **C++ sensor streaming application** developed to integrate an **Orbbec Femto Bolt RGB-D camera** into a Digital Twin sensing pipeline via a **network-based interface**.

Rather than tightly coupling the camera SDK to downstream systems, this project adopts a **decoupled, distributed architecture**: raw sensor frames are captured using the native Orbbec SDK and streamed over TCP to a separate PSI-based ingestion pipeline. This design mirrors real-world Digital Twin and cyber-physical system architectures.

---

## Key Objectives
- Capture RGB (and future depth) data from a 3D camera using the native SDK
- Decouple sensor acquisition from downstream processing
- Enable network-based ingestion into PSI pipelines
- Support time-aligned multimodal data fusion across processes

---

## Architecture

# Orbbec Sender App – Networked RGB-D Sensor Streaming

## Overview
This repository contains a **C++ sensor streaming application** developed to integrate an **Orbbec Femto Bolt RGB-D camera** into a Digital Twin sensing pipeline via a **network-based interface**.

Rather than tightly coupling the camera SDK to downstream systems, this project adopts a **decoupled, distributed architecture**: raw sensor frames are captured using the native Orbbec SDK and streamed over TCP to a separate PSI-based ingestion pipeline. This design mirrors real-world Digital Twin and cyber-physical system architectures.

---

## Key Objectives
- Capture RGB (and future depth) data from a 3D camera using the native SDK
- Decouple sensor acquisition from downstream processing
- Enable network-based ingestion into PSI pipelines
- Support time-aligned multimodal data fusion across processes

---

## Architecture

Orbbec Femto Bolt (RGB-D)
↓
Native C++ Orbbec SDK
↓
TCP Frame Streaming
↓
PSI Receiver (C#)
↓
PsiStore → PsiStudio


This separation allows sensor acquisition to evolve independently from synchronization, modeling, and visualization layers.

---

## Frame Protocol Design
Each frame is transmitted as a structured binary message consisting of:
- A fixed-size header (metadata)
- A raw payload (RGB or depth buffer)

### Header Fields
- Stream type (RGB / Depth)
- Resolution and pixel format
- Payload size
- Optional capture timestamp

This protocol is designed to be:
- Extensible (supports depth and additional modalities)
- Language-agnostic
- Robust to partial or malformed frames

---

## Tech Stack
- **Language**: C++
- **SDK**: OrbbecSDK v2.x (Femto Bolt compatible)
- **Networking**: TCP (Winsock)
- **Platform**:
  - Windows (x64)
- **Build Tools**:
  - Visual Studio

---

## Research Context
This application supports research in:
- Digital Twin systems
- Distributed sensing architectures
- Multimodal data synchronization
- Mixed Reality (MR) and XR environments

By streaming data over the network, the system enables:
- Sensor capture on dedicated hardware
- Independent scaling of ingestion and analysis pipelines
- Integration with cloud-based or multi-device DT systems

---

## Current Capabilities
- Live RGB capture from Orbbec Femto Bolt
- Robust stream profile discovery (device-adaptive)
- TCP-based frame streaming
- Verified interoperability with PSI pipelines

---

## Planned Extensions
- Depth stream integration (16-bit depth frames)
- Hardware-based capture timestamps
- Frame compression for bandwidth efficiency
- Multi-sensor synchronization (RGB + Depth + XR pose)
- Deployment across multiple machines

---

## Relation to Digital Twin Project
This sender application forms the **sensor acquisition layer** of a larger Digital Twin platform. When combined with PSI-based ingestion and PsiStudio visualization, it enables real-time validation of temporal alignment across heterogeneous sensors—an essential requirement for reliable DT modeling and simulation.
