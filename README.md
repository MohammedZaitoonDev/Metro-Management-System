# Cairo Metro Management System

A console-based C++ application simulating the Cairo Metro network. The system handles multi-line route and fare calculations, commuter accounts, subscription plans, a Smart Wallet, and an administrative dashboard with analytics reports, backed by local file persistence.

## Features

### Commuter Portal
* **Account Management:** Register new accounts (with auto-generated IDs), log in, and update profile credentials, subscriptions, or wallet balances.
* **Route & Fare Calculation:** Supports Cairo Metro Lines 1, 2, and 3 (including both **Cairo University** and **Rod El Farag** branches). Automatically detects interchange stations (`El-Shohadaa`, `Sadat (Tahrir Square)`, `Attaba`, `Nasser`, `Cairo University`, and `Kit Kat`), computes total stations traversed, and maps trips to 4 fare zones:
  * **Zone 1:** 1–9 stations
  * **Zone 2:** 10–16 stations
  * **Zone 3:** 17–23 stations
  * **Zone 4:** 24+ stations
* **Subscriptions & Smart Wallet:**
  * Supports 5 built-in plans: `smart_wallet`, `scholar`, `general_monthly`, `general_yearly`, and `elderly_people`.
  * Tracks activation/expiration dates, remaining trips, zone coverage, and automatic renewals.
  * Smart Wallet enforces top-ups in multiples of 10 EGP up to a maximum balance of 400 EGP.
* **Ride History:** Displays a formatted table of the commuter's past rides (date, entry/exit stations, station count, fare/remaining rides, and subscription type).

### Admin Dashboard
* **User Management:** View all registered commuters, search by user ID, edit user data, or delete accounts.
* **Station Network Management:** Add, rename, or remove stations across Lines 1, 2, and 3 (automatically synchronizes shared Line 3 stations before `Kit Kat`).
* **Pricing & Subscription Control:** Edit zone ticket prices and add, modify, or delete subscription plans.
* **System Logs & Reports:**
  * View ride history across all users.
  * Generate statistical reports: **Subscription Distribution**, **Zone Usage Breakdown**, and **Top 5 Commuters by Rides**.

## Project Structure

```text
Metro-Management-System/
├── Metro Project.sln
├── MetroProject.vcxproj
├── MetroProject.vcxproj.filters
├── Source.cpp                 # Main application source code
├── lines/                     # Metro station lists per line/branch
│   ├── line1.txt
│   ├── line2.txt
│   ├── line3cairo.txt
│   └── line3rodelfarag.txt
├── users_data2.txt            # Persisted commuter accounts
├── RecordsOfRides.txt         # Persisted ride logs
├── ticket_prices.txt          # Zone ticket fares (Zones 1–4)
├── subscription_types.txt     # Active subscription names
└── sub_*.txt                  # Subscription costs, durations, trips, and names
```

## Tech Stack
* **Language:** C++ (Standard Library: `iostream`, `fstream`, `iomanip`, `string`, `ctime`, `cmath`)
* **Storage:** Plain-text file persistence (`.txt`)
* **IDE:** Visual Studio

## Getting Started

### Prerequisites
* Visual Studio with the **Desktop development with C++** workload (Windows), or any standard C++ compiler (note: `localtime_s` is used for Windows date retrieval).

### Running the Project
1. Clone the repository:
   ```bash
   git clone [https://github.com/MohammedZaitoonDev/Metro-Management-System.git](https://github.com/MohammedZaitoonDev/Metro-Management-System.git)
   cd Metro-Management-System
   ```
2. Open `Metro Project.sln` in Visual Studio.
3. Ensure the working directory contains the `lines/` folder and the `.txt` data files.
4. Build and run the project (`Ctrl + F5`).

### Default Admin Credentials
* **Username:** `Admin`
* **Password:** `Admin@2025`
