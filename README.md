# Geant4-LGAD-Simulation

**Monte Carlo Simulation of a Low Gain Avalanche Detector (LGAD) using Geant4**

This repository contains a C++ simulation of a Low Gain Avalanche Detector (LGAD) developed using the Geant4 toolkit. This project was developed as part of my academic research and thesis work to investigate the energy deposition profile and track Gamma photons across different layers of the detector.

---

## Project Overview

Low Gain Avalanche Detectors (LGADs) are specialized silicon detectors designed to provide excellent timing resolution by incorporating an internal gain layer. This simulation models the interaction of primary gamma photons with the LGAD structure, tracking the physical processes to evaluate:
* Energy deposition distribution across distinct detector layers.
* Particle tracking, survival rates, and absorption efficiency.

---

## Detector Geometry & Physics Model

The simulated detector is constructed with the following primary physical volumes (layers) in the beam path:

* **Air Gap:** Modeled to simulate realistic environmental beam conditions.
* **Cathode:** The initial metallic contact layer.
* **Gain Layer:** The highly doped region featuring a high electric field responsible for avalanche multiplication.
* **Bulk Silicon:** The primary active and thickest interaction volume.
* **Substrate:** The foundational silicon layer backing the bulk.

---

## Key Results & Physical Analysis

The simulation was executed with **100,000 primary Gamma photons**. The results demonstrate the physical behavior of the particles and the functional characteristics of the LGAD.

### 1. Particle Tracking & Efficiency
The trajectory and final states of the primary particles were tracked during the run:
* **Generated Particles:** 100,000 Gamma photons.
* **Reached Gain Layer:** 93,200 photons (~93.2%). A vast majority of the incident particles successfully penetrate the initial layers and reach the sensitive region.
* **Stopped in Air:** 5,230 photons (~5.2%) were absorbed before reaching the detector.
* **Stopped in Bulk:** 1,510 particles deposited their remaining kinetic energy and stopped completely within the bulk.
* **Escaped:** Only 60 photons (~0.06%) traversed the entire detector without interacting.

### 2. Energy Deposition Profile
The total energy deposited by the particles was extracted at each simulation step and categorized by logical volume:
* **Air (0.8%):** Minimal energy loss, consistent with the low density of air.
* **Cathode (1.3%):** Minor energy deposition in the thin initial metallic layer.
* **Gain Layer (24.6%):** A significant fraction of energy is deposited here, highlighting the critical role of this layer where the avalanche multiplication process is initiated.
* **Bulk Silicon (72.1%):** As the thickest layer of the detector, the bulk accounts for the majority of particle interactions and total energy deposition.
* **Substrate (1.2%):** Very little energy reaches the substrate, as the interactions predominantly conclude within the bulk silicon.

---

## Technical Implementation Details

The project follows standard Geant4 object-oriented architecture. Key classes include:

* **PrimaryGeneratorAction:** Handles the generation of the initial Gamma photons.
* **DetectorConstruction:** Defines the materials, logical volumes, and precise geometry of the detector layers.
* **SteppingAction:** Contains the core analytical logic. Utilizes `GetTotalEnergyDeposit()` to extract energy deposited at every step and cross-references geometrical volumes to track particle states.
* **EventAction & RunAction:** Aggregates step-level data into event-level statistics and generates the final output report.

---

## How to Build and Run

### Prerequisites
* Geant4 (compiled with Qt/OpenGL support for visualization)
* CMake
* C++ Compiler (GCC/Clang)
* ROOT (for data analysis)
