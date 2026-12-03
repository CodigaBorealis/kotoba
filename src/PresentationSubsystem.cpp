#include "Kotoba/Systems/Presentation/PresentationSubsystem.hpp"

namespace Kotoba{

    void PresentationSubsystem::presentScene(Scene& scene){

        rndr.beginFrame();

        auto commands{extrctor.collectDrawCommands(scene)};

        rndr.submitBatch(commands);

        rndr.draw();

        rndr.endFrame();
    }

}