# SkyShield-IDS: Lightweight Multi-Class Intrusion Detection Across Enterprise and IoT Traffic

Code, trained models and results of the master's thesis *Development of Lightweight Deep Learning Architectures for Multi-Attack Prediction in IoT and Drone Systems* (Imam Mohammad Ibn Saud Islamic University) and of the related journal manuscript.

The study examines whether a single lightweight model can detect multiple attack types in traffic from two different network environments. CICIDS2017 (enterprise) and CIC-IoT2023 (IoT), which share no feature names, are aligned through thirteen semantically unified features and an eight-class taxonomy (BENIGN, Botnet, BruteForce, DDoS, DoS, PortScan, Spoofing, WebAttack). Duplicate feature vectors are removed before splitting, so that no test vector occurs in the training data.

## Models

| Model | Description | Parameters (merged) |
|---|---|---|
| SkyShield-IDS | 1D-CNN (64 and 128 filters) with Efficient Channel Attention after each convolution, global average pooling and a skip branch (Model E of the ablation study) | 44,110 |
| SkyShield-IDS-S | Student with every width divided by 4, trained with knowledge distillation (T = 3, alpha = 0.4) | 3,358 |
| SkyShield-IDS-Q8, SkyShield-IDS-S-Q8 | Full-integer INT8 TensorFlow Lite versions (post-training quantization) | |

SkyShield-IDS is used as a reference lightweight model. A multilayer perceptron of the same size reaches the same Macro F1 (notebook 19), so the results should not be read as an advantage of the convolutional design. The model definitions are in [`src/models.py`](src/models.py).

## Main results (merged configuration, test split)

| Result | Value |
|---|---|
| SkyShield-IDS, Macro F1 | 0.609 ± 0.010 over three seeds |
| SkyShield-IDS, Macro F1 with decision offsets tuned on the validation split | 0.681 (false alarm rate 22.7% to 12.3%) |
| SkyShield-IDS-S, Macro F1 | 0.584 ± 0.001 over three seeds; about 9.0 KB RAM and 4 ms per record estimated on an Arduino Nicla Vision (Cortex-M7) |
| Teacher with softened class weights, tuned offsets | 0.710 ± 0.003 (0.703 at a 5% and 0.663 at a 1% false alarm budget) |
| Student with softened class weights and distillation, tuned offsets | 0.677 ± 0.006 |
| Size-matched MLP (45,256 parameters) | 0.609 ± 0.008, the same as SkyShield-IDS |
| Pruned CART (3,070 stored values, 50.2 KB flash, 116 bytes static RAM), tuned offsets | 0.723 |
| Compact XGBoost 100×4, tuned offsets | 0.734 |
| Domain-aware system (selector and two specialists), teacher size | 0.691, false alarm rate 8.0% |
| Merged model against single-dataset models on the same 13 features | within 0.024 to 0.043 Macro F1 |
| Cross-dataset transfer (13 features, 7 classes) | Macro F1 drops by 93% to 97% |
| Dataset-of-origin test (XGBoost on the 13 features) | 100.0% accuracy |
| INT8 post-training quantization, merged student | Macro F1 0.583 to 0.393 |

The full results are reported in the thesis and the manuscript. The JSON files in [`results/`](results/) contain the per-run values of notebooks 04 to 08.

## Repository structure

```
notebooks/   Colab notebooks of the experiments (see below)
src/         Model definitions (Models A to E, student, distillation loss, class weights)
models/
  keras/     Trained Keras models: final_* (SkyShield-IDS), cross_* (cross-dataset), kd_* (SkyShield-IDS-S), nokd_* (student without distillation)
  tflite/    TensorFlow Lite float32 and INT8 models of the teachers and distilled students
results/     Per-run results and the split manifest
```

The raw CSV files are expected under `MyDrive/Thesis/data/cicids2017/` and `MyDrive/Thesis/data/ciciot2023/`.

Configurations: `config1_merged` (13 unified features, 8 classes), `config2_cicids2017` (62 features, 7 classes) and `config3_ciciot2023` (37 features, 8 classes).

## Notebooks

| Notebook | Content |
|---|---|
| 01_data_cleaning_and_splits | Loading and cleaning of the raw CSV files, mapping of the labels to the eight unified classes and initial stratified splits |
| 02a_feature_engineering_and_unification | Feature sets of the three configurations, including the thirteen unified features of the merged configuration |
| 02b_duplicate_vectors_and_final_splits | Removal of invalid values and duplicate feature vectors, majority labels for conflicting vectors, final 64/16/20 stratified splits and scaling |
| 03_model_variants | Models A to E and a timing test |
| 04_ablation_study | Three-fold cross-validation of the five variants in the three configurations and model selection |
| 05_final_training_and_cross_dataset | Final training of SkyShield-IDS and the cross-dataset evaluation |
| 06_feature_distribution_shift | Kolmogorov-Smirnov analysis of the unified features |
| 07_knowledge_distillation | SkyShield-IDS-S with and without distillation |
| 08_int8_quantization | Full-integer INT8 post-training quantization and CPU latency |
| 09_qat_feasibility | Compatibility check of quantization-aware training (tfmot) |
| 10_tree_baselines_and_origin_test | XGBoost and Random Forest baselines, compact XGBoost models and the dataset-of-origin test |
| 11_repeated_runs_and_training_variants | Repeated runs in the merged configuration, early stopping on Macro F1 and softened class weights |
| 12_decision_offsets_and_int8_calibration | Post-hoc decision offsets and INT8 calibration variants |
| 13_repeated_runs_all_configurations | Repeated runs with seeds 1 and 2 for the remaining experiments |
| 14_domain_aware_comparator | Source selector and two specialists against the unified models |
| 15_classical_baselines_and_budgets | Pruned CART, shallow Random Forest and logistic regression, false alarm budgets and compiled flash size on a Cortex-M7 |
| 16_feature_audit | Value-level check of the 13 unified features and an alignment test of packet lengths and flags |
| 17_per_class_results | Per-class precision, recall and F1 with tuned offsets |
| 18_softened_weight_pipeline | Students trained with softened class weights, with and without distillation, three seeds |
| 19_mlp_and_feature_order_controls | Size-matched MLP baselines and SkyShield-IDS on permuted feature orders |
| 20_reproducibility_ram_latency | Split identifiers and manifest, static RAM on a Cortex-M7 and end-to-end CPU latency |

The microcontroller estimates of the neural models were obtained with Edge Impulse (EON Compiler) for the Arduino Nicla Vision from the TensorFlow Lite files in `models/tflite/`. They are platform estimates, not measurements on a physical board.

## Reproducibility

[`results/reproducibility/manifest.json`](results/reproducibility/manifest.json) lists, for each configuration and split, the number of records, the class and source counts, SHA-256 checksums of the stored split files and the result of a check that no feature vector occurs in more than one split (zero overlap in all three configurations). Running notebooks 01, 02a and 02b on the same CSV releases should reproduce these checksums. A 64-bit identifier of every stored feature vector, with its class and dataset of origin, is available from the authors on request.

## Data

The datasets are not included. They are available from the Canadian Institute for Cybersecurity:

* CICIDS2017: https://www.unb.ca/cic/datasets/ids-2017.html (CSV release, 78 features)
* CIC-IoT2023: https://www.unb.ca/cic/datasets/iotdataset-2023.html (merged CSV release with 39 features)

## Running the notebooks

The notebooks were run on Google Colab (GPU runtimes for training, CPU runtimes for quantization, the classical baselines and latency) and read and write Google Drive paths of the form `/content/drive/MyDrive/Thesis/outputs_v3/`. To run them elsewhere, change the path constants in the first code cell of each notebook. Training notebooks save a checkpoint after every epoch and resume after an interruption.

```bash
git clone https://github.com/ReemBulayhan/lightweight-ids-iot-uav.git
cd lightweight-ids-iot-uav
pip install -r requirements.txt
```

## Author

Reem Bulayhan Bandar Almutairi, M.Sc. in Artificial Intelligence, Imam Mohammad Ibn Saud Islamic University

Supervisor: Dr. Mostafa Ibrahim

## License

MIT License (see [LICENSE](LICENSE)).
