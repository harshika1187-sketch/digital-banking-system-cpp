# Digital Banking & Transaction System
A C++17 console-based educational banking simulator using OOP, std::map and text-file persistence.
## Run
Compile: `g++ -std=c++17 main.cpp -o bank.exe`
Windows PowerShell: `.\bank.exe`
Linux/macOS: `./bank.exe` (or compile with -o bank)
## Features
Create accounts; deposit, withdraw, transfer whole INR amounts; balance enquiry; transaction history. Rejects invalid amounts, missing accounts, duplicate IDs and insufficient balance. Data persists in accounts.txt and history.txt.
## Demo
Create accounts 101 (Asha) and 102 (Riya). Deposit 1000 into 101, transfer 300 to 102, check balances (700 and 300). Attempt to withdraw 800 from 101; it is rejected. Restart to check persistence.
## Limitations
Uses fictitious funds only; no authentication, encryption, concurrency or atomic database transactions. Not a real banking system.
