import rsa

def test_aller_retour():
    pub, priv = rsa.generate_keys(256)
    assert rsa.decrypt(rsa.encrypt("test 123", pub), priv) == "test 123"

def test_primalite():
    assert rsa.is_probable_prime(104729)
    assert not rsa.is_probable_prime(104730)

def test_inverse():
    assert (rsa.mod_inverse(3, 11) * 3) % 11 == 1
