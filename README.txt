This is a slight modification of the JUCE AudioPlugin example using CMake, to demonstrate a leak 
with `juce::Typeface::createSystemTypefaceFor` on Windows.

To build, clone JUCE somewhere.
Then generate this cmake project, setting the JUCE_PATH option
to point the place you clone JUCE. See the JUCE Cmake docs for more info.

On the current JUCE develop (`e26c69e7bf35c9c800ac826c74d258d5fbafd1eb`)
there seems to be a creeping memory leak every time the plugin editor is opened.
