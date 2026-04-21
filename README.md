# 🔐 Password Manager in C

## 📌 Project Description

This project is a simple **Password Manager** developed using the C programming language. It allows users to securely store, retrieve, search, and delete account credentials. The system uses **basic XOR encryption** to protect passwords from being stored in plain text.

---

## 🎯 Objectives

* To provide a secure way to store passwords
* To implement file handling in C
* To demonstrate basic encryption techniques
* To create a menu-driven console application

---

## ⚙️ Features

* ➕ Add new account (Website, Username, Password)
* 📄 View all saved accounts
* 🔍 Search account by website name
* ❌ Delete account
* 🔐 Basic encryption and decryption using XOR

---

## 🛠️ Technologies Used

* Programming Language: C
* Concepts: File Handling, Structures, Encryption
* Compiler: GCC / Turbo C / CodeBlocks

---

## 📂 File Structure

* `password_manager.c` → Main source code
* `data.txt` → Stores encrypted account data

---

## 🚀 How to Run

### Step 1: Compile

```bash
gcc password_manager.c -o pm
```

### Step 2: Execute

```bash
./pm
```

👉 For Windows:

```bash
pm.exe
```

---

## 📖 How It Works

* User selects an option from the menu
* Data is entered and stored in a file
* Passwords are encrypted using XOR logic before saving
* While viewing, data is decrypted temporarily for display

---

## 🔐 Security Note

This project uses **basic XOR encryption**, which is suitable for learning purposes. It is not recommended for real-world secure applications.

---

## ⚠️ Limitations

* No advanced encryption (like AES)
* No graphical interface
* Single-user system
* Does not support spaces in input

---

## 🔮 Future Enhancements

* Add master password authentication
* Implement strong encryption (AES)
* Develop GUI version
* Add cloud storage support

---

## 👨‍💻 Author

* Devansh Vashisth

---

## 📌 License

This project is for educational purposes only.
