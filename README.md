# Merging CICIDS2017 and CIC-IoT2023: A Leakage-Aware Benchmark and Evaluation of Lightweight Multi-Class Intrusion Detection

Code, trained models and results of the study *Merging CICIDS2017 and CIC-IoT2023: A Leakage-Aware Benchmark and Evaluation of Lightweight Multi-Class Intrusion Detection* (Imam Mohammad Ibn Saud Islamic University).

The study builds a leakage-aware merged benchmark from CICIDS2017 (enterprise) and CIC-IoT2023 (IoT), which share no feature names, and uses it to evaluate a compact reference model. The two datasets are aligned through thirteen semantically paired features and an eight-class taxonomy (BENIGN, Botnet, BruteForce, DDoS, DoS, PortScan, Spoofing, WebAttack). Duplicate feature vectors are removed before splitting, so that no test vector occurs in the training data.

## Models

| Model | Description | Parameters (merged) |
|---|---|---|
| SkyShield | Reference model: 1D-CNN (64 and 128 filters) with Efficient Channel Attention after each convolution, global average pooling and a skip branch (Model E of the ablation study) | 44,110 |
| SkyShield-Mini | Student with every width divided by 4, trained with knowledge distillation (T = 3, alpha = 0.4) | 3,358 |
| SkyShield-Lite | INT8 version of SkyShield obtained by quantization-aware training after a Conv2D (1, k) rewrite | 44,110 |

SkyShield is used as a reference model, not as a superior design. In float32, a multilayer perceptron of the same size reaches the same Macro F1 (notebooks 19 and 25). The model definitions are in [`src/models.py`](src/models.py).

## Main results (merged configuration, test split)

Values over three seeds are mean ± standard deviation; "tuned" means per-class decision offsets tuned on the validation split.

| Result | Value |
|---|---|
| SkyShield, Macro F1 (default / tuned) | 0.609 ± 0.010 / 0.693 ± 0.010 |
| SkyShield-Mini, Macro F1 (default / tuned) | 0.584 ± 0.001 / 0.672 ± 0.003; about 9.0 KB RAM and 4 ms per record estimated on a Cortex-M7 |
| SkyShield, post-training INT8, tuned | 0.582 ± 0.019 |
| SkyShield-Lite (quantization-aware training), tuned | 0.698 ± 0.005; 61.0 KB, about 13.1 KB RAM and 2 ms per record estimated on a Cortex-M7 |
| Size-matched MLP-T after quantization-aware training, tuned | 0.682 ± 0.014 (below SkyShield-Lite in every seed; not significant across runs, Welch p = 0.18) |
| Teacher with softened class weights, tuned | 0.710 ± 0.003 |
| Pruned CART (3,070 stored values, 50.2 KB flash, 116 bytes static RAM), tuned | 0.723 |
| Compact XGBoost 100×4, tuned | 0.734 |
| Domain-aware system (selector and two specialists), teacher size, tuned | 0.691, false alarm rate 8.0% |
| Merged model against single-dataset models on the same 13 features | within 0.024 to 0.043 Macro F1 |
| Cross-dataset transfer (13 features, 7 classes) | Macro F1 drops by 93% to 97% |
| Dataset-of-origin test (XGBoost on the 13 features) | 100.0% accuracy, unchanged after per-domain alignment |

The full results are reported in the manuscript. The JSON files in [`results/`](results/) contain the per-run values of notebooks 04 to 08.

## Repository structure

```
notebooks/   Colab notebooks of the experiments, in the order of the manuscript (see below)
src/         Model definitions (Models A to E, student, distillation loss, class weights)
models/
  keras/     Trained Keras models: final_* (SkyShield), cross_* (cross-dataset), kd_* (SkyShield-Mini), nokd_* (student without distillation)
  tflite/    TensorFlow Lite float32 and post-training INT8 models of the teachers and students, and the quantization-aware INT8 models
             of the merged configuration (teacher_config1_merged_qat_int8 = SkyShield-Lite, student_kd_config1_merged_qat_int8)
results/     Per-run results and the split manifest
```

The raw CSV files are expected under `MyDrive/Thesis/data/cicids2017/` and `MyDrive/Thesis/data/ciciot2023/`.

Configurations: `config1_merged` (13 unified features, 8 classes), `config2_cicids2017` (62 features, 7 classes) and `config3_ciciot2023` (37 features, 8 classes).

## Notebooks

| Notebook | Content | Manuscript |
|---|---|---|
| **Benchmark** | | |
| 01_data_cleaning_and_splits | Loading and cleaning of the raw CSV files, mapping of the labels to the eight unified classes and initial stratified splits | Datasets and cleaning; class taxonomy |
| 02a_feature_engineering_and_unification | Feature sets of the three configurations, including the thirteen unified features of the merged configuration | Feature unification |
| 02b_duplicate_vectors_and_final_splits | Removal of invalid values and duplicate feature vectors, majority labels for conflicting vectors, final 64/16/20 stratified splits and scaling | Leakage removal and partitioning |
| 16_feature_audit | Value-level check of the 13 unified features and an alignment test of packet lengths and flags | Feature unification |
| **Reference model** | | |
| 03_model_variants | Models A to E and a timing test | Model architecture |
| 04_ablation_study | Three-fold cross-validation of the five variants in the three configurations and model selection | Ablation study |
| 05_final_training_and_cross_dataset | Final training of SkyShield and the cross-dataset evaluation | Final training; cross-dataset evaluation |
| 07_knowledge_distillation | SkyShield-Mini with and without distillation | Knowledge distillation |
| **Quantization and deployment** | | |
| 08_int8_quantization | Full-integer INT8 post-training quantization and CPU latency | Post-training quantization |
| 09_qat_feasibility | Compatibility check of quantization-aware training (tfmot) | Quantization-aware training |
| 23_qat_conv2d | Conv2D (1, k) rewrite and quantization-aware training of the merged teacher and student (SkyShield-Lite) | Quantization-aware training |
| **Controlled evaluation** | | |
| 10_tree_baselines_and_origin_test | XGBoost and Random Forest baselines, compact XGBoost models and the dataset-of-origin test | Tree-based baselines; feature shift |
| 11_repeated_runs_and_training_variants | Repeated runs in the merged configuration, early stopping on Macro F1 and softened class weights | Repeated runs |
| 12_decision_offsets_and_int8_calibration | Post-hoc decision offsets and INT8 calibration variants | Decision offsets |
| 13_repeated_runs_all_configurations | Repeated runs with seeds 1 and 2 for the remaining experiments | Repeated runs |
| 14_domain_aware_comparator | Source selector and two specialists against the unified models | Domain-aware comparator |
| 15_classical_baselines_and_budgets | Pruned CART, shallow Random Forest and logistic regression, false alarm budgets and compiled flash size on a Cortex-M7 | Classical baselines; false alarm budgets |
| 17_per_class_results | Per-class precision, recall and F1 with tuned offsets | Rare classes |
| 18_softened_weight_pipeline | Students trained with softened class weights, with and without distillation, three seeds | Softened class weights |
| 19_mlp_and_feature_order_controls | Size-matched MLP baselines and SkyShield on permuted feature orders | Architecture controls |
| 21_hpsearch_and_int8_analysis | Learning rate and batch size search, and layer-wise analysis of the INT8 loss | Hyperparameter search; INT8 analysis |
| 22_alignment_and_statistics | Per-domain standardization, quantile transform and CORAL, bootstrap intervals, McNemar tests, distance to the training data | Per-domain alignment; statistics; distance analysis |
| **Robustness over seeds** | | |
| 24_robustness_three_seeds | Decision offsets and false alarm budgets for seeds 42, 1 and 2, additional bootstrap intervals, quantization-aware training of the seed 1 and 2 models, and refits of the classical baselines and origin classifiers | Repeated runs; quantization-aware training |
| 25_architecture_vs_mlp | SkyShield and SkyShield-Mini against the size-matched MLPs seed by seed: per-class F1, distance to the training data, post-training and quantization-aware INT8 | Architecture controls |
| 26_int8_seed_comparison | Paired bootstrap and McNemar tests of the quantization-aware INT8 models against the INT8 MLPs for each seed | Architecture controls |
| 27_logistic_regression_convergence | Logistic regression baseline refitted to convergence (up to 5,000 iterations), tuned offsets and false alarm budgets for seeds 42, 1 and 2 | Classical baselines |
| 28_per_source_and_quantile_seeds | Results of the shortlisted models by dataset of origin from the saved test predictions, and the teacher retrained on per-domain quantile features with seeds 1 and 2 | False alarm budgets and rare classes; per-domain alignment |
| **Reproducibility** | | |
| 20_reproducibility_ram_latency | Split identifiers and manifest, static RAM on a Cortex-M7 and end-to-end CPU latency | Data availability; latency |

The microcontroller estimates of the neural models were obtained with Edge Impulse (EON Compiler) for the Arduino Nicla Vision from the TensorFlow Lite files in `models/tflite/`. They are platform estimates, not measurements on a physical board.

## Reproducibility

[`results/reproducibility/manifest.json`](results/reproducibility/manifest.json) lists, for each configuration and split, the number of records, the class and source counts, SHA-256 checksums of the stored split files and the result of a check that no feature vector occurs in more than one split (zero overlap in all three configurations). Running notebooks 01, 02a and 02b on the same CSV releases should reproduce these checksums. A 64-bit identifier of every stored feature vector, with its class and dataset of origin, is available from the authors on request.

## Data

The datasets are not included. They are available from the Canadian Institute for Cybersecurity:

* CICIDS2017: https://www.unb.ca/cic/datasets/ids-2017.html (CSV release, 78 features)
* CIC-IoT2023: https://www.unb.ca/cic/datasets/iotdataset-2023.html (merged CSV release with 39 features)

## Running the notebooks

The notebooks were run on Google Colab (GPU runtimes for training, CPU runtimes for quantization, the classical baselines and latency) and read and write Google Drive paths of the form `/content/drive/MyDrive/Thesis/outputs_v3/`. To run them elsewhere, change the path constants in the first code cell of each notebook. Training notebooks save a checkpoint after every epoch and resume after an interruption. Notebooks 23 to 26 install `tf_keras` and `tensorflow-model-optimization` in their first cell.

```bash
git clone https://github.com/ReemBulayhan/lightweight-ids-iot.git
cd lightweight-ids-iot
pip install -r requirements.txt
```

## Authors

Reem Bulayhan Bandar Almutairi and Mostafa Ibrahim, Department of Computer Science, Imam Mohammad Ibn Saud Islamic University

## License

MIT License (see [LICENSE](LICENSE)).
