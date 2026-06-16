#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
// コンストラクタ
// apvts の初期化にはパラメータレイアウトが必要なので、
// createParameters() を呼び出してコンストラクタ初期化リストで渡している。
//==============================================================================
GainAudioProcessor::GainAudioProcessor()
    : apvts(*this, nullptr, "Parameters", createParameters())
{
}

GainAudioProcessor::~GainAudioProcessor() {}

//==============================================================================
// パラメータレイアウトの定義
// ここでスライダーの名前・範囲・デフォルト値を決める。
// ボコーダー完成時は、ここにバンド数・Attack・Releaseなどを追加していく。
//==============================================================================
juce::AudioProcessorValueTreeState::ParameterLayout
GainAudioProcessor::createParameters()
{
    juce::AudioProcessorValueTreeState::ParameterLayout layout;

    // ゲインパラメータ
    // ID "gain" でどこからでも参照できる
    layout.add(std::make_unique<juce::AudioParameterFloat>(
        "gain",     // パラメータID（コード内での参照キー）
        "Gain",     // 表示名（DAWのオートメーションレーンに表示される）
        -60.0f,     // 最小値 [dB]：ほぼ無音
         12.0f,     // 最大値 [dB]：原音より少し大きく
          0.0f      // デフォルト値 [dB]：増減なし
    ));

    return layout;
}

//==============================================================================
// 再生準備
// 今はゲインだけなので何もしないが、
// ボコーダーのフィルタ初期化などはここに書く。
//==============================================================================
void GainAudioProcessor::prepareToPlay(double /*sampleRate*/,
                                        int /*samplesPerBlock*/)
{
    // 将来：フィルタのリセット・バッファの確保などをここに書く
}

void GainAudioProcessor::releaseResources()
{
    // 将来：確保したバッファを解放する処理をここに書く
}

//==============================================================================
// 音声処理（メインループ）
// DAWから約5〜10msごとに呼ばれる。重い処理はここに書かない。
// メモリ確保・ファイルI/O・UIの更新は禁止（音切れの原因になる）。
//==============================================================================
void GainAudioProcessor::processBlock(juce::AudioBuffer<float>& buffer,
                                       juce::MidiBuffer& /*midiMessages*/)
{
    // apvts からゲイン値（dB）をスレッドセーフに取得
    // load() はアトミック読み取り。音声スレッドから安全に呼べる。
    float gainDb = apvts.getRawParameterValue("gain")->load();

    // dB → 線形倍率に変換
    // 例）0dB → 1.0倍、-6dB → 約0.5倍、-60dB → 約0.001倍
    float gainLinear = juce::Decibels::decibelsToGain(gainDb);

    // 全チャンネル（左右ステレオなど）にゲインを適用
    for (int ch = 0; ch < buffer.getNumChannels(); ++ch)
    {
        buffer.applyGain(
            ch,                        // チャンネル番号
            0,                         // 開始サンプル
            buffer.getNumSamples(),    // サンプル数
            gainLinear                 // 倍率
        );
    }
}

//==============================================================================
// エディター（UI）の生成
// GenericAudioProcessorEditor は apvts のパラメータを
// 自動でスライダーとして表示してくれるJUCE標準のUI。
// 将来はここをカスタムUIに差し替える。
//==============================================================================
juce::AudioProcessorEditor* GainAudioProcessor::createEditor()
{
    return new juce::GenericAudioProcessorEditor(*this);
}

//==============================================================================
// プラグインのエントリーポイント
// DAWがこの関数を呼び出してプラグインを生成する。
// JUCEのマクロが自動で探してくれるので、名前を変えてはいけない。
//==============================================================================
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new GainAudioProcessor();
}