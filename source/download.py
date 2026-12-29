

from sklearn.datasets import load_diabetes

diabetes = load_diabetes(as_frame=True)
diabetes.frame.to_csv("diabetes.csv", index=False)