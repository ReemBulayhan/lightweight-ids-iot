# lightweight-ids-iot

TensorFlow / Keras code for multi-class IDS experiments on CICIDS2017 + CIC-IoT2023 (13 shared features, 8 classes): 1D-CNN with ECA, knowledge distillation, TFLite INT8 (PTQ and QAT), tree and linear baselines, cross-dataset tests.

## Layout

```
notebooks/      Colab notebooks, run in numeric order
src/models.py   model builders (A-E, student), KD loss, class weights
models/keras/   trained Keras models
models/tflite/  TFLite fp32 / INT8 models
results/        JSON / CSV results per notebook, split manifest
```

TFLite file names: `teacher_config1_merged_qat_int8` = SkyShield-Lite, `student_kd_config1_merged_qat_int8` = student after QAT.

Configs: `config1_merged` (13 features, 8 classes), `config2_cicids2017` (62 features, 7 classes), `config3_ciciot2023` (37 features, 8 classes).

## Setup

```bash
git clone https://github.com/ReemBulayhan/lightweight-ids-iot.git
cd lightweight-ids-iot
pip install -r requirements.txt
```

Data (not included):

- CICIDS2017 CSV: https://www.unb.ca/cic/datasets/ids-2017.html -> `MyDrive/Thesis/data/cicids2017/`
- CIC-IoT2023 merged CSV: https://www.unb.ca/cic/datasets/iotdataset-2023.html -> `MyDrive/Thesis/data/ciciot2023/`

The notebooks use Drive paths `/content/drive/MyDrive/Thesis/outputs_v3/`. To run elsewhere, edit the path constants in the first code cell. Training cells checkpoint every epoch and resume after a disconnect. Notebooks 09 and 23-26 install `tf_keras` + `tensorflow-model-optimization` in their first cell.

## Notebooks

| # | What it does | Runtime | Results (`results/`) |
|---|---|---|---|
| 01 | clean CSVs, label map, splits | CPU | `data` |
| 02a | feature sets, 13 shared features | CPU | `features_v2` |
| 02b | dedup vectors, label conflicts, final 64/16/20 splits | CPU | `features_v3` |
| 03 | models A-E, timing | GPU | - |
| 04 | 3-fold CV of A-E | GPU | `ablation` |
| 05 | final training + cross-dataset test | GPU | `final_training` |
| 06 | feature distributions (KS) | CPU | `feature_shift` |
| 07 | student with / without KD | GPU | `knowledge_distillation` |
| 08 | TFLite fp32 / INT8 PTQ, CPU latency | CPU | `int8_quantization` |
| 09 | tfmot QAT compatibility check | CPU | - |
| 10 | XGBoost / RF baselines, origin test | CPU | `baselines_v1` |
| 11 | seeds 1-2, F1 early stopping, softened weights | GPU | `seeds_v1` |
| 12 | decision offsets, INT8 calibration | CPU | `posthoc_v1` |
| 13 | seeds 1-2, configs 2-3, cross-dataset, RF | GPU | `seeds_v2` |
| 14 | selector + two specialists | GPU | `domain_aware_v1` |
| 15 | CART / shallow RF / LR, FA budgets, Cortex-M7 C export | CPU | `baselines_v2` |
| 16 | shared feature checks | CPU | `feature_check_v1` |
| 17 | per-class P/R/F1 with offsets | CPU | - (prints tables) |
| 18 | softened weights: teacher + students, 3 seeds | GPU | `softened_v1` |
| 19 | MLP-T / MLP-S, permuted feature order | GPU | `mlp_v1` |
| 20 | split hashes + manifest, Cortex-M7 RAM, end-to-end latency | CPU | `reproducibility` |
| 21 | LR x batch grid, INT8 layer debug | GPU | `hpsearch_v1` |
| 22 | per-domain scaling / quantile / CORAL, bootstrap, McNemar, NN distance | GPU | `alignment_stats_v1` |
| 23 | QAT with Conv2D (1,k) rewrite | GPU | `qat_v1` |
| 24 | offsets / budgets / QAT for seeds 1-2, baseline refits | GPU | `robustness_v1` |
| 25 | model E vs MLP per seed, PTQ / QAT of MLPs | GPU | `architecture_v1` |
| 26 | QAT INT8 vs MLP INT8 per seed | GPU | `int8ci_v1` |
| 27 | logistic regression to convergence | CPU | `logreg_v1` |
| 28 | per-source eval, quantile model seeds 1-2 | GPU | `source_eval_v1` |
| 29 | figures: confusion matrix, Macro F1 vs size | CPU | - (`outputs_v3/figures_v1/`) |

`results/reproducibility/manifest.json`: split sizes, class / source counts, SHA-256 of split files, cross-split overlap check.

Logs, checkpoints, predictions and model files are not in `results/`.

`results/baselines_v2/c_code/`: generated C sources of the CART, shallow Random Forest, logistic regression and compact XGBoost models compiled for Arm Cortex-M7 (-Os); `results/reproducibility/c_build/selector.c` is used in the RAM accounting of notebook 20.

Microcontroller estimates: the six merged `config1_merged` files in `models/tflite/` (teacher and student; float32, INT8 PTQ, QAT INT8) were profiled in Edge Impulse Studio with the EON Compiler for the Arduino Nicla Vision (Cortex-M7 and Cortex-M4 cores). This step was done in the Edge Impulse web UI, not in a notebook.

## License

MIT
