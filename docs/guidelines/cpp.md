# C++ Coding Guidelines

- Follow the [C++ Core Guidelines](https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines) — enforced automatically via `cpp/.clang-tidy` (`make cpp-check` and CI).
- **Ownership & RAII:** Prefer value semantics and smart pointers (`std::unique_ptr`); avoid owning raw pointers (Rule of Zero). Resource Acquisition Is Initialization (RAII) manages all lifetimes.
- **Memory:** Prefer fixed/stack storage (`std::array`, `constexpr`) over unnecessary dynamic heap allocation.
- **Types & Safety:** Express intent via `std::optional`, `std::span`, `const`, `noexcept`, `requires`, and `[[nodiscard]]`; avoid undefined behavior (UB) and compile warning-free (`-Wall -Wextra -Wpedantic` / `/W4`).
