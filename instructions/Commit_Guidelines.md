# Commit Guidelines

Follow these conventions when writing commit messages to keep the project history clear and consistent.

## Format

```text
<type>: <short description>
```

## Commit Types

| Type      | Description                                                   |
|---        |---                                                            |
| `feat`    | Add a new feature                                             |
| `fix`     | Fix a bug                                                     |
| `docs`    | Add or update documentation                                   |
| `chore`   | Perform maintenance or configuration tasks                    |
| `refactor`| Restructure code without changing its behavior                |
| `test`    | Add or update tests                                           |
| `style`   | Apply code formatting changes without affecting functionality |

## Examples

```sh
git commit -m "feat: implement string conversion"
git commit -m "fix: handle empty input"
git commit -m "docs: add project README"
git commit -m "chore: create initial header file"
git commit -m "refactor: simplify string parsing"
git commit -m "test: add tests for ft_strlen"
git commit -m "style: fix code indentation"
```

## Best Practices

- Use the imperative mood (e.g., `add`, `fix`, `implement`).
- Keep the description short and meaningful.
- Use lowercase for the type and description.
- Do not end the commit message with a period.
- Describe what the commit changes, not what you did.