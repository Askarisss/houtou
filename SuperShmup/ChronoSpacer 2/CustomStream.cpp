#include "CustomStream.h"

void CustomStream::SetMuffle(bool status)
{
	isMuffled = status;
}

void CustomStream::load(const sf::SoundBuffer& buffer)
{
    // extraction des échantillons audio du buffer, vers notre propre conteneur
    m_samples.assign(buffer.getSamples(), buffer.getSamples() + buffer.getSampleCount());
    muffled_samples.assign(buffer.getSamples(), buffer.getSamples() + buffer.getSampleCount());


    // remise à zéro de la position de lecture
    m_currentSample = 0;

    const float amplify = 3;
    const int amount = 100;

    float sum = 0;

    for (int i = 0; i < muffled_samples.size(); i++)
    {

        if (i == 0)
        {
            for (int j = 0; j < amount; j++)
            {
                int index = (i - j + muffled_samples.size()) % muffled_samples.size();

                sum += m_samples[index];
            }
        }
        else
        {
            int indexIn = i;
            int indexOut = (i - amount + muffled_samples.size()) % muffled_samples.size();

            sum += m_samples[indexIn];
            sum -= m_samples[indexOut];
        }

        int sample = sum / amount;
        muffled_samples[i] = sample * amplify;
    }

    // initialisation de la classe de base
    initialize(buffer.getChannelCount(), buffer.getSampleRate());
}

bool CustomStream::onGetData(Chunk& data)
{
    // nombre d'échantillons à renvoyer à chaque fois que cette fonction est appelée ;
        // dans une implémentation plus robuste, on utiliserait plutôt une durée fixe
        // plutôt qu'un nombre arbitraire d'échantillons
    const int samplesToStream = 10000;

    // affectation des prochains échantillons à jouer
    data.samples = isMuffled ? &muffled_samples[m_currentSample] : &m_samples[m_currentSample];



    // a-t-on atteint la fin du son ?
    if (m_currentSample + samplesToStream <= m_samples.size())
    {
        // fin non atteinte : on envoie les échantillons et on continue
        data.sampleCount = samplesToStream;
        m_currentSample += samplesToStream;

        return true;
    }
    else
    {
        // fin atteinte : on envoie ce qu'il reste d'échantillons et on stoppe la lecture
        data.sampleCount = m_samples.size() - m_currentSample;
        m_currentSample = m_samples.size();

        return false;
    }

}

void CustomStream::onSeek(sf::Time timeOffset)
{
    // calcul du numéro d'échantillon correspondant, en fonction du taux d'échantillonnage et du nombre de canaux
    m_currentSample = static_cast<std::size_t>(timeOffset.asSeconds() * getSampleRate() * getChannelCount());
}
