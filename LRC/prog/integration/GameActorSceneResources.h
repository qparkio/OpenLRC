#pragma once
#include <memory>

namespace lrc::game {
class GameProcessCarModelVisual;
class GameProcessTextureResources;

//File resource factories, distinct from the GRP DynModel factory. They use
//the same native actor registry, model graph, shader and managed textures.
class GameActorSceneResources final {
public:
    GameActorSceneResources(GameProcessCarModelVisual&,GameProcessTextureResources&);
    ~GameActorSceneResources();
    void Register(); //0068B948 LOD and0070356C geometry-tree factories
private:
    struct State;
    std::unique_ptr<State> state_;
};
}
