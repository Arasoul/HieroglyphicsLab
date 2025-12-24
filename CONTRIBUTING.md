# Contributing

Thanks for your interest! Here's how to contribute.

## Ways to Contribute

- Report bugs
- Suggest features
- Improve documentation
- Submit code

## Reporting Bugs

Open an issue with:
- What you did
- What happened
- What should have happened
- Your system info (Windows version, GPU, etc.)

## Code Style

Keep it simple:
- 4 spaces for indentation
- Clear variable names
- Comments for complex parts
- Match existing code style

```cpp
// Good
void calculateDistance() {
    float distance = glm::length(point2 - point1);
}

// Also good
void addAnnotation(const glm::vec3& position) {
    // Create new annotation
    Annotation ann;
    ann.position = position;
}
```

## Pull Request Process

1. Fork the repository
2. Create a branch: `git checkout -b feature/your-feature`
3. Make your changes
4. Test that it builds and runs
5. Commit: `git commit -m "Add your feature"`
6. Push: `git push origin feature/your-feature`
7. Open a Pull Request on GitHub

## Commit Messages

Keep them simple:

```bash
git commit -m "Add CSV export feature"
git commit -m "Fix measurement calculation bug"
git commit -m "Update user guide"
```

## Testing

Before submitting:
- [ ] Code compiles without errors
- [ ] Program runs without crashes
- [ ] Your feature works as expected
- [ ] Didn't break existing features

## Questions?

Open an issue with the "Question" label.

## License

By contributing, you agree your code will use the MIT License.
