#include <iostream>
#include <fmod.hpp>
#include <fmod_errors.h>

using namespace std;

int main() {
    FMOD_RESULT result;
    FMOD::System* pSystem = nullptr;

    // Create the FMOD system
    result = FMOD::System_Create(&pSystem);
    if (result != FMOD_OK) {
        cout << "FMOD System creation failed: " << FMOD_ErrorString(result) << endl;
        return -1;
    }

    // Initialize the FMOD system
    result = pSystem->init(32, FMOD_INIT_NORMAL, nullptr);
    if (result != FMOD_OK) {
        cout << "FMOD initialization failed: " << FMOD_ErrorString(result) << endl;
        return -1;
    }

    // Create the sound
    FMOD::Sound* pSound = nullptr;
    result = pSystem->createSound("C:/Users/Bao Computer/Downloads/alligator3.wav", FMOD_DEFAULT, nullptr, &pSound);
    if (result != FMOD_OK) {
        cout << "Failed to create sound: " << FMOD_ErrorString(result) << endl;
        return -1;
    }

    // Play the sound
    FMOD::Channel* pChannel = nullptr;
    result = pSystem->playSound(pSound, nullptr, false, &pChannel);
    if (result == FMOD_OK) {
        cout << "Sound is Playing" << endl;
    }
    else {
        cout << "Failed to play sound: " << FMOD_ErrorString(result) << endl;
        return -1;
    }

    bool bIsPlaying = true;
    while (bIsPlaying) {
        pChannel->isPlaying(&bIsPlaying); // Check if the sound is still playing
        pSystem->update(); // Update FMOD system
    }

    // Clean up
    pSound->release();
    pSystem->close();
    pSystem->release();

    return 0;
}

