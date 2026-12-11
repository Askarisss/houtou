#include <SFML/Audio.hpp>
#include <vector>


class CustomStream : public sf::SoundStream 
{
public:
    void SetMuffle(bool status);
    void load(const sf::SoundBuffer& buffer);

private:
    bool onGetData(Chunk& data);
    void onSeek(sf::Time timeOffset);
    
    bool isMuffled = false;
    std::vector<sf::Int16> m_samples;
    std::vector<sf::Int16> muffled_samples;
    std::size_t m_currentSample;
};