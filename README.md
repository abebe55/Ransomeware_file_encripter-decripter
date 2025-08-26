

---
<h1 style="color:red;">Student Name : Abebe Marye</h1>

<h1 style="color:blue;">Moo Project – File Encryption, Detection, and Safe Decryption</h1>

  

## **Overview**

The `Moo Project` is a secure file handling tool designed to encrypt, detect, and safely decrypt files containing sensitive data. It ensures that only files that are properly encrypted are decrypted, preventing accidental data corruption. Additionally, it can scan for the keyword **“moo”** within files across directories.

---

## **Features**

### **1. File Encryption**

* Encrypt single or multiple files at once.
* Prevents re-encrypting files that are already encrypted.
* Ensures safe encryption with a **magic number** to mark encrypted files.
* Example usage:

```bash
./encrypt test_files/sample.txt
./encrypt test_files/*
```

### **2. File Decryption**

* Safely decrypt single or multiple files at once.
* Decrypts only files previously encrypted (identified by the magic number).
* Skips files that are already decrypted to prevent data loss.
* Example usage:

```bash
./decrypt test_files/sample.txt
./decrypt test_files/*
```

### **3. Detection of Encrypted Files**

* Detects which files are encrypted and which are not.
* Works recursively for directories.
* Example usage:

```bash
./detect test_files
./detect test_files/sample.txt
```

### **4. File Scanning**

* Scans files or directories recursively for the keyword **“moo”**.
* Reports the files containing **“moo”**.
* Example usage:

```bash
python3 protector_flex.py test_files
```

### **5. Integrated Python Protector**

* Combines scanning and safe decryption in one step.
* Ensures files are decrypted only if encrypted.
* Avoids overwriting already decrypted files.
* Automatically reports files containing **“moo”**.
* Example usage:

```bash
python3 protector_flex.py test_files
```

---

## **Project Structure**

```
moo_project/
├── encrypt.c          # C program to encrypt files not encrypted before
├── decrypt.c          # C program to decrypt files not only encrypted
├── detect.c           # C program to detect encrypted files
├── protector_flex.py  # Python script to scan decripted files & safely decrypt files 
├── Makefile           # Compile and manage project
├── README.md          # Project documentation
└── test_files/        # Sample files for testing
```

---

## **Usage Workflow**

1. **Compile all C programs**:

```bash
make
```

2. **Encrypt files**:

```bash
./encrypt test_files/*
```

3. **Detect encrypted files**:

```bash
./detect test_files
```

4. **Safely scan and decrypt**:

```bash
python3 protector_flex.py test_files
```

5. **Clean compiled binaries**:

```bash
make clean
```

---

## **Safety Features**

* Only decrypt files with a valid **magic number**.
* Automatically skips already decrypted files.
* Prevents accidental overwriting or corruption of non-encrypted files.
* Provides a complete report of files containing sensitive keywords (**“moo”**) before performing actions.

---

## **Dependencies**

* **Python 3** (for the protector script)
* **GCC** or any C compiler (for encrypt, decrypt, detect programs)
* Tested on **Kali Linux**, works on any Linux environment.

---


