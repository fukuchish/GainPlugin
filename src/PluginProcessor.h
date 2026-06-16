#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_audio_utils/juce_audio_utils.h>
#include <juce_dsp/juce_dsp.h>

/**
 * GainAudioProcessor
 * このプラグインのメインクラス。
 * DAWからの音声データを受け取り、ゲイン調整を行って返す。
 */
class GainAudioProcessor : public juce::AudioProcessor
{
public:
    //==========================================================================
    // コンストラクタ・デストラクタ
    //==========================================================================

    GainAudioProcessor();
    ~GainAudioProcessor() override;

    //==========================================================================
    // 音声処理（JUCEが自動的に呼び出す）
    //==========================================================================

    /** 再生開始前に呼ばれる。サンプルレートなどの準備をする場所 */
    void prepareToPlay(double sampleRate, int samplesPerBlock) override;

    /** 再生停止時に呼ばれる。確保したリソースを解放する場所 */
    void releaseResources() override;

    /** 実際の音声処理。ここがプラグインの心臓部 */
    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    //==========================================================================
    // エディター（UI）
    //==========================================================================

    /** DAWがUIウィンドウを開くときに呼ばれる */
    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    //==========================================================================
    // プラグイン情報（DAWに自分のことを伝える）
    //==========================================================================

    const juce::String getName() const override { return "GainPlugin"; }
    bool acceptsMidi() const override { return false; } // MIDIは使わない
    bool producesMidi() const override { return false; }
    double getTailLengthSeconds() const override { return 0.0; } // リバーブ余韻なし

    //==========================================================================
    // プリセット管理（今回は使わないが実装が必要）
    //==========================================================================

    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram(int) override {}
    const juce::String getProgramName(int) override { return {}; }
    void changeProgramName(int, const juce::String&) override {}

    //==========================================================================
    // 状態の保存・読み込み（DAWのプロジェクト保存に使われる）
    //==========================================================================

    void getStateInformation(juce::MemoryBlock&) override {}
    void setStateInformation(const void*, int) override {}

    //==========================================================================
    // パラメータ管理
    // AudioProcessorValueTreeState (apvts) はJUCEの推奨パラメータ管理クラス。
    // スライダーとパラメータの同期・オートメーション対応を自動でやってくれる。
    //==========================================================================

    juce::AudioProcessorValueTreeState apvts;

private:
    //==========================================================================
    // パラメータのレイアウト（種類・範囲・初期値）を定義する静的関数
    //==========================================================================

    static juce::AudioProcessorValueTreeState::ParameterLayout createParameters();

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(GainAudioProcessor)
};