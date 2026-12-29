#include "particle_manager.hpp"

ParticleManager::ParticleManager() {

}

ParticleManager::~ParticleManager() {

}

void ParticleManager::update() {

    Particle newParticle(
        {
            (float) GetRandomValue(0, GetScreenWidth()),
            (float) GetRandomValue(0, GetScreenHeight())
        }, 
        5.0f, 
        {
            (float) GetRandomValue(-200, 200) + GetMouseDelta().x * 3.0f,
            (float) GetRandomValue(-200, 200) + GetMouseDelta().y * 3.0f
        }
    );

    emit(newParticle);

    for(auto &particle : particles) {

        if(particle.isAlive) {

            particle.lifeTimeRemaining -= GetFrameTime();

            if(particle.lifeTimeRemaining < 0.0f)
                particle.isAlive = false;

            particle.update();
        }
    }
}

void ParticleManager::draw() {

    for(auto &particle : particles) {

        if(particle.isAlive)
            particle.draw();
    }
}

void ParticleManager::emit(const Particle newParticle) {
    
    for(auto &particle : particles) {

        if(!particle.isAlive) {

            particle = newParticle;

            return;
        }     
    }
}
