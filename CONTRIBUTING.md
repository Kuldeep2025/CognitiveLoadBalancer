# Contributing to Cognitive Load Balancer

Thank you for your interest in contributing to the Cognitive Load Balancer project!

## How to Contribute

### Reporting Bugs

If you find a bug, please create an issue with:
- Clear description of the problem
- Steps to reproduce
- Expected vs actual behavior
- System information (OS, compiler version)
- Screenshots if applicable

### Suggesting Enhancements

For feature requests:
- Explain the use case
- Describe the expected behavior
- Provide mockups or examples if possible

### Code Contributions

1. **Fork the repository**
2. **Create a feature branch**
   ```bash
   git checkout -b feature/your-feature-name
   ```

3. **Make your changes**
   - Follow the existing code style
   - Add comments for complex logic
   - Update documentation if needed

4. **Test your changes**
   ```bash
   make clean
   make
   ./bin/CognitiveLoadBalancer
   ```

5. **Commit your changes**
   ```bash
   git commit -m "Add: Brief description of changes"
   ```

6. **Push to your fork**
   ```bash
   git push origin feature/your-feature-name
   ```

7. **Create a Pull Request**

## Coding Standards

### C++ Style Guide

- **Indentation**: 4 spaces (no tabs)
- **Naming Conventions**:
  - Classes: `PascalCase`
  - Functions: `camelCase`
  - Variables: `camelCase`
  - Constants: `UPPER_SNAKE_CASE`
  - Private members: prefix with underscore (optional)

- **Comments**:
  - Use `//` for single-line comments
  - Use `/* */` for multi-line comments
  - Document all public methods
  - Explain complex algorithms

### File Organization

- Header files (`.h`) in `include/`
- Implementation files (`.cpp`) in `src/`
- Documentation in `docs/`
- Keep related functionality together

### Code Quality

- No compiler warnings
- Use const correctness
- Avoid memory leaks
- Handle edge cases
- Follow DRY principle

## Project Structure

```
CognitiveLoadBalancer/
├── include/          # Header files
├── src/              # Implementation files
├── docs/             # Documentation
├── .vscode/          # VS Code configuration
├── Makefile          # Build configuration
└── README.md         # Project overview
```

## Building and Testing

### Build Commands

```bash
# Standard build
make

# Clean build
make clean
make

# Debug build
make debug

# Release build
make release

# Run after build
make run
```

### Testing

- Manually test all features
- Verify no memory leaks (use valgrind)
- Test edge cases
- Test with various input types

## Documentation

When adding features:
- Update README.md
- Update USER_MANUAL.md
- Add inline code comments
- Update class documentation

## Questions?

Feel free to open an issue for:
- Clarification on existing code
- Implementation guidance
- Architecture decisions
- Best practices

## License

By contributing, you agree that your contributions will be licensed under the same terms as the project.

---

Thank you for contributing! 🎉
