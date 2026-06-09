# 👻 Laverna Specter

> Ghost Engine for Android 10 — Advanced Runtime Environment Layer for KernelSU with SusFS Integration.

![Platform](https://img.shields.io/badge/Android-10-green)
![Architecture](https://img.shields.io/badge/Architecture-arm64--v8a-blue)
![Root](https://img.shields.io/badge/Root-KernelSU-red)
![License](https://img.shields.io/badge/Status-Experimental-orange)

---

## 📖 Overview

**Laverna Specter** is a KernelSU module designed to provide a lightweight runtime engine for Android 10 devices. It integrates several low-level components to prepare and manage system environments during the boot process while maintaining compatibility with modern KernelSU-based setups.

This project focuses on:

* Native executable deployment using C++.
* Early boot initialization.
* SusFS-aware runtime behavior.
* Modular packaging for KernelSU.
* Developer-friendly build workflow using Android NDK.

---

## ✨ Features

* ⚙️ Native ARM64 executables built with Android NDK.
* 🚀 Optimized for Android 10 environments.
* 🔒 Designed for KernelSU deployments.
* 🧩 SusFS-aware integration.
* 📦 Automated module packaging.
* 🔧 Incremental versioning system.
* 🏗 Clean and maintainable project structure.

---

## 🏗 Project Structure

```text
Laverna/
├── build.sh
├── customize.sh
├── laverna_postfs.cpp
├── laverna_svc.cpp
├── laverna_susfs.cpp
├── laverna_utils.h
├── laverna_prop.h
├── jni/
│   ├── Android.mk
│   └── Application.mk
└── README.md
```

### Components

#### `laverna_postfs`

Executed during the early boot stage.

Responsibilities:

* Environment initialization.
* Early runtime preparation.
* Configuration loading.

---

#### `laverna_svc`

Background service component.

Responsibilities:

* Runtime management.
* Service orchestration.
* Internal task coordination.

---

#### `laverna_susfs`

SusFS integration component.

Responsibilities:

* SusFS interaction.
* Runtime synchronization.
* Filesystem-related operations.

---

## ⚠️ Compatibility

### Supported

* Android 10 (API 29)
* ARM64 (`arm64-v8a`)
* KernelSU environments
* SusFS-enabled kernels

### Not Officially Tested

* Android 11+
* Magisk
* APatch
* Non-SusFS kernels

---

## 🔨 Build Requirements

### Windows

* Git Bash
* Android NDK r27d
* PowerShell

### Linux

* Android NDK
* zip utility
* bash

---

## 📦 Building

### Clone Repository

```bash
git clone https://github.com/yukinime/Laverna-ksu-module.git
cd laverna
```

### Compile

```bash
bash build.sh
```

The build system will automatically:

1. Clean previous builds.
2. Compile native binaries.
3. Generate module metadata.
4. Package installer assets.
5. Produce the final flashable ZIP.

---

## 📁 Build Output

After a successful build:

```text
Laverna-Specter_vXX-susfs-release.zip
```

will be generated in the project root.

---

## 🧪 Manual Native Build

For developers who prefer direct NDK compilation:

```bash
/c/ndk/android-ndk-r27d/ndk-build.cmd \
NDK_PROJECT_PATH=. \
APP_BUILD_SCRIPT=./jni/Android.mk \
NDK_APPLICATION_MK=./jni/Application.mk \
APP_CPPFLAGS="-std=c++17 -Wall -Wextra -O3 -fexceptions -frtti"
```

---

## 🤝 Contributing

Contributions are welcome.

Please ensure that:

* Code follows existing conventions.
* Changes are documented.
* Build scripts remain cross-platform whenever possible.
* Pull requests include clear descriptions of modifications.

### Development Workflow

1. Fork the repository.
2. Create a feature branch.

```bash
git checkout -b feature/your-feature
```

3. Commit your changes.

```bash
git commit -m "Add: description of feature"
```

4. Push to your fork.

```bash
git push origin feature/your-feature
```

5. Open a Pull Request.

---

## 📝 Coding Guidelines

### C++

* Prefer modern C++17 practices.
* Keep native components modular.
* Avoid unnecessary dependencies.
* Handle failures gracefully.
* Preserve backward compatibility whenever feasible.

### Shell Scripts

* Use defensive scripting.
* Validate inputs.
* Fail early with descriptive errors.
* Maintain readability.

---

## 🛡 Disclaimer

This software is provided for research, development, and educational purposes.

Users are responsible for ensuring that deployment, testing, and usage comply with applicable laws, regulations, device policies, and third-party terms of service.

The authors and contributors assume no liability for damages, data loss, device instability, or other consequences arising from the use of this project.

---

## 👥 Credits

* **Whxdev**
* **Amlabs**
* **apex-coder**

Special thanks to the KernelSU and open-source Android development communities for their continued innovation and collaboration.

---

## 📄 License

Choose an appropriate license before public release.

Recommended options:

* MIT License
* Apache License 2.0
* GPLv3

---

> "Build responsibly. Document thoroughly. Contribute openly."
