//==============================================================================
// SoundBank Class
//==============================================================================
#ifndef _CSOUNDBANK_H_
	#define _CSOUNDBANK_H_

#include <SDL2/SDL.h>
#include <SDL2/SDL_mixer.h>
#include <vector>

//==============================================================================
class CSoundBank {
	public:
		static CSoundBank           SoundControl;

		std::vector<Mix_Chunk*>     SoundList;

	public:
		CSoundBank();

		int OnLoad(char* File);

		void OnCleanup();

	public:
		void Play(int ID);
};

//==============================================================================

#endif


