# task-cli

Installation:

1. inside the project's root directory execute the following commands:


```chmod u+x installer.sh```

This will make the installer script executable
    
```./installer.sh ./build/task-cli```
    
This will create a symlink of the application executable into ~/.local/bin,
that helps to run the application directly from the terminal

2. Might get issues with installation for cmocka library not found,
so am gonna keep testing as a way for CI/CD pipelines only
and not let it get into final executable.









