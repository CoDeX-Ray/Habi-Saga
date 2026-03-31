#ifndef ENGINE_H
#define ENGINE_H

class Engine {
public:
    Engine();
    ~Engine();
    void Run();
private:
    bool isRunning;
    void GameLoop();
};

#endif
